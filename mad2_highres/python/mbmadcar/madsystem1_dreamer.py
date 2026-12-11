import argparse
import os
import time
from pathlib import Path

import gymnasium as gym
import numpy as np
from gymnasium.wrappers import RecordVideo

import ray
from ray.tune.registry import register_env
from ray.rllib.algorithms.algorithm import Algorithm
from ray.rllib.algorithms.dreamerv3.dreamerv3 import DreamerV3Config
import torch
from torch.utils.tensorboard import SummaryWriter

from mbmadcar.carparameters import CarParameters

TARGET_ENV_STEPS = 1_000_000
DEFAULT_RUN_DIR = Path("runs") / "dreamer"
DEFAULT_CHECKPOINT_INTERVAL = 1_000
DEFAULT_VIEWER_EPISODES = 10
DEFAULT_VIEWER_SEED = 0
EVALUATION_INTERVAL = 100

# CarsysTrack truncates each episode at vehdyn.t > 5.0s (see carsys_track.py step()); RLlib
# reuses the same persistent evaluation env across many evaluation rounds and only calls
# reset() again 100+ training iterations later, and RecordVideo (with the default
# video_length=0/inf) only flushes a finished episode's video to disk on that *next* reset()
# call - so a video can sit unsaved in memory for a very long time (only appearing on
# interpreter shutdown/Ctrl+C). A finite video_length makes RecordVideo flush each
# episode before RLlib returns from evaluation, allowing it to be grouped with its checkpoint.
_EPISODE_STEPS = int(round(5.0 / CarParameters().dt))


class CheckpointRecordVideo(RecordVideo):
    """Record each evaluation episode into the directory selected by the driver."""

    def __init__(self, *args, video_dir_file: str, **kwargs):
        self.video_dir_file = Path(video_dir_file)
        super().__init__(*args, **kwargs)
        self.base_name_prefix = self.name_prefix

    def reset(self, **kwargs):
        video_dir = Path(self.video_dir_file.read_text().strip())
        video_dir.mkdir(parents=True, exist_ok=True)
        self.video_folder = os.path.abspath(video_dir)
        self.name_prefix = f"{video_dir.parent.name}-{self.base_name_prefix}"
        return super().reset(**kwargs)


def make_carsys_track_env(env_config):
    # Runs inside Ray env-runner worker processes, which don't re-execute this
    # module's top-level imports, so the CarsysTrack-v0 gym.register() needs to
    # happen here too.
    import mbmadcar.carsys_track  # noqa: F401

    env = gym.make("CarsysTrack-v0", render_mode=env_config.get("render_mode"))
    video_dir = env_config.get("video_dir")
    if video_dir:
        # Every evaluation round (and every vectorized env within a round) builds its own
        # RecordVideo with an episode counter that restarts at 0, so a fixed name_prefix
        # would make concurrent/successive env instances race to write the same .mp4 file,
        # silently corrupting or dropping it. Make the prefix unique per worker/vector-index
        # and per round (timestamp) so each recording gets its own file.
        prefix = f"carsys_track-eval-w{env_config.worker_index}-v{env_config.vector_index}-{time.time_ns()}"
        env = CheckpointRecordVideo(
            env,
            video_folder=video_dir,
            video_dir_file=env_config["video_dir_file"],
            episode_trigger=lambda ep_id: True,
            name_prefix=prefix,
            video_length=_EPISODE_STEPS,
        )
    return env

register_env("carsys_track_env", make_carsys_track_env)
register_env("carsys_track_eval_env", make_carsys_track_env)


def save_checkpoint_rollout(algo, checkpoint_path: Path) -> list[Path]:
    """Evaluate a restored Dreamer policy and write videos into its checkpoint."""
    video_dir = checkpoint_path / "videos"
    video_dir.mkdir(parents=True, exist_ok=True)
    video_dir_file = Path(algo.evaluation_config.env_config["video_dir_file"])
    video_dir_file.write_text(str(video_dir))
    algo.evaluate()
    return list(video_dir.glob("*.mp4"))


def view_checkpoint_rollouts(algo, episode_count: int, seed: int) -> None:
    """Display deterministic Dreamer rollouts across reproducibly randomized episodes."""
    import mbmadcar.carsys_track  # noqa: F401

    module = algo.get_module()
    module.eval()
    device = next(module.parameters()).device
    env = gym.make("CarsysTrack-v0", render_mode="human")
    step_duration = float(CarParameters().dt)
    render_interval = max(1, int(np.ceil(1.0 / (env.metadata["render_fps"] * step_duration))))
    dreamer_model = module.dreamer_model
    if device.type == "cpu":
        torch.set_num_threads(1)

    for env_runner_group in (algo.env_runner_group, algo.eval_env_runner_group):
        if env_runner_group is not None:
            env_runner_group.foreach_env_runner(
                lambda env_runner: env_runner.stop(),
                local_env_runner=False,
                healthy_only=False,
            )

    try:
        for episode_index in range(episode_count):
            observation, _ = env.reset(seed=seed + episode_index)
            state = {
                key: value.unsqueeze(0).to(device)
                for key, value in module.get_initial_state().items()
            }
            is_first = torch.tensor([1.0], dtype=torch.float32, device=device)
            episode_reward = 0.0
            episode_steps = 0
            env.render()
            viewer = env.unwrapped._viewer

            while viewer.is_running():
                step_started_at = time.perf_counter()
                observation_tensor = torch.as_tensor(
                    np.asarray(observation, dtype=np.float32),
                    dtype=torch.float32,
                    device=device,
                ).unsqueeze(0).unsqueeze(0)
                with torch.inference_mode():
                    action, state = dreamer_model.forward_inference(
                        observations=observation_tensor,
                        previous_states=state,
                        is_first=is_first,
                    )

                observation, reward, terminated, truncated, _ = env.step(
                    action.cpu().numpy()[0]
                )
                episode_reward += reward
                episode_steps += 1
                if episode_steps % render_interval == 0:
                    env.render()
                is_first.fill_(False)

                if terminated or truncated:
                    break

                time.sleep(max(0.0, step_duration - (time.perf_counter() - step_started_at)))

            if not viewer.is_running():
                break
            print(
                f"Viewer episode {episode_index + 1}/{episode_count} | "
                f"Reward: {episode_reward:.1f}, Steps: {episode_steps}"
            )
    finally:
        env.close()


def scalar_metrics(values, prefix: str = "") -> dict[str, float | int | bool]:
    """Flatten RLlib's nested metrics to values accepted by TensorBoard."""
    metrics = {}
    for key, value in values.items():
        metric_name = f"{prefix}/{key}" if prefix else str(key)
        if isinstance(value, dict):
            metrics.update(scalar_metrics(value, metric_name))
        elif isinstance(value, (bool, int, float, np.number)):
            numeric_value = value.item() if isinstance(value, np.generic) else value
            if isinstance(numeric_value, bool) or np.isfinite(numeric_value):
                metrics[metric_name] = numeric_value
    return metrics


def main(
    run_dir: Path,
    checkpoint_interval: int,
    rollout_checkpoint: str | None,
    viewer_checkpoint: str | None,
):
    run_dir = run_dir.resolve()
    checkpoint_dir = run_dir / "checkpoints"
    tensorboard_dir = run_dir / "tensorboard"
    if viewer_checkpoint:
        viewer_checkpoint_path = Path(viewer_checkpoint).resolve()
        ray.init(ignore_reinit_error=True)
        algo = Algorithm.from_checkpoint(viewer_checkpoint_path)
        try:
            view_checkpoint_rollouts(
                algo,
                episode_count=DEFAULT_VIEWER_EPISODES,
                seed=DEFAULT_VIEWER_SEED,
            )
        finally:
            algo.stop()
            ray.shutdown()
        return
    if rollout_checkpoint:
        rollout_checkpoint_path = Path(rollout_checkpoint).resolve()
        ray.init(ignore_reinit_error=True)
        algo = Algorithm.from_checkpoint(rollout_checkpoint_path)
        try:
            video_paths = save_checkpoint_rollout(
                algo,
                rollout_checkpoint_path,
            )
            print(f"Saved checkpoint rollout videos: {len(video_paths)}")
        finally:
            algo.stop()
            ray.shutdown()
        return

    checkpoint_dir.mkdir(parents=True, exist_ok=True)
    tensorboard_dir.mkdir(parents=True, exist_ok=True)
    evaluation_video_dir = run_dir / "evaluation_videos_staging"
    evaluation_video_dir.mkdir(parents=True, exist_ok=True)
    evaluation_video_dir_file = run_dir / "evaluation_video_dir.txt"
    evaluation_video_dir_file.write_text(str(evaluation_video_dir))
    ray.init(ignore_reinit_error=True)

    config = (
        DreamerV3Config()
        .environment(env="carsys_track_env")
        .training(
            model_size="M",
            training_ratio=1024,
        )
        .reporting(
            report_dream_data=False,
            report_images_and_videos=True,
        )
        .env_runners(
            # Single local runner prevents sample fragmentation across workers
            num_env_runners=2,
            num_envs_per_env_runner=4,
        )
        .learners(
            num_learners=1,
            num_gpus_per_learner=1,
        )
        .evaluation(
            evaluation_interval=EVALUATION_INTERVAL,
            evaluation_duration=2,
            evaluation_duration_unit="episodes",
            evaluation_sample_timeout_s=300,
            evaluation_config=DreamerV3Config.overrides(
                env="carsys_track_eval_env",
                env_config={
                    "render_mode": "rgb_array",
                    "video_dir": str(evaluation_video_dir),
                    "video_dir_file": str(evaluation_video_dir_file),
                },
                explore=False,  # Evaluate deterministically
            ),
        )
    )

    algo = config.build()
    tensorboard = SummaryWriter(log_dir=str(tensorboard_dir))
    tensorboard.add_text(
        "run/config",
        f"algorithm: DreamerV3\ntarget_env_steps: {TARGET_ENV_STEPS}\ncheckpoint_interval: {checkpoint_interval}",
    )

    print("\n--- Training DreamerV3 on carsys_track-v0 ---")
    next_checkpoint_steps = checkpoint_interval
    last_checkpoint_steps = None
    try:
        for i in range(1, 100001):
            checkpoint_path = checkpoint_dir / f"checkpoint_iteration_{i:05d}"
            evaluation_expected = i % EVALUATION_INTERVAL == 0
            if evaluation_expected:
                video_dir = checkpoint_path / "videos"
                video_dir.mkdir(parents=True, exist_ok=True)
                evaluation_video_dir_file.write_text(str(video_dir))
            result = algo.train()

            train_metrics = result.get("env_runners", {})
            env_steps = train_metrics.get("num_env_steps_sampled_lifetime", 0)
            evaluation_result = result.get("evaluation")
            evaluation_ran = bool(evaluation_result)
            eval_metrics = (evaluation_result or {}).get("env_runners", {})
            eval_reward = eval_metrics.get("episode_return_mean", None)
            eval_len = eval_metrics.get("episode_len_mean", None)
            evaluation_complete = eval_reward is not None and np.isfinite(eval_reward)

            if evaluation_complete:
                eval_str = f"Reward: {eval_reward:.1f}, Steps: {eval_len:.1f}"
            else:
                eval_str = "Skipped / In-progress"

            print(
                f"Iteration {i:05d} | Env steps: {env_steps:>8.0f} | "
                f"Eval Status -> {eval_str}"
            )
            for metric_name, metric_value in scalar_metrics(result).items():
                tensorboard.add_scalar(metric_name, metric_value, global_step=int(env_steps))
            tensorboard.flush()

            if env_steps >= next_checkpoint_steps and evaluation_complete:
                checkpoint = algo.save(checkpoint_dir=str(checkpoint_path))
                print(
                    f"Saved checkpoint: {checkpoint.checkpoint.path} | "
                    f"Eval reward: {eval_reward:.1f}"
                )
                last_checkpoint_steps = env_steps
                while next_checkpoint_steps <= env_steps:
                    next_checkpoint_steps += checkpoint_interval
            elif evaluation_expected:
                # Evaluation videos without a matching checkpoint are not retained.
                for video_path in (checkpoint_path / "videos").glob("*.mp4"):
                    video_path.unlink(missing_ok=True)
                (checkpoint_path / "videos").rmdir()
                checkpoint_path.rmdir()
            if env_steps >= TARGET_ENV_STEPS:
                break

        if env_steps != last_checkpoint_steps:
            checkpoint_path = checkpoint_dir / f"checkpoint_iteration_{i:05d}"
            checkpoint = algo.save(checkpoint_dir=str(checkpoint_path))
            print(f"Saved final checkpoint: {checkpoint.checkpoint.path}")
    finally:
        tensorboard.close()
        algo.stop()
        ray.shutdown()

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Train DreamerV3 or render a saved checkpoint rollout.")
    parser.add_argument("--run-dir", type=Path, default=DEFAULT_RUN_DIR, help="Root folder for checkpoints and videos.")
    parser.add_argument("--checkpoint-interval", type=int, default=DEFAULT_CHECKPOINT_INTERVAL, help="Save a checkpoint every N environment steps.")
    parser.add_argument("--rollout-checkpoint", type=str, default=None, help="Skip training and render a rollout from this RLlib checkpoint.")
    parser.add_argument("--viewer-checkpoint", type=str, default=None, help="Skip training and show randomized live MuJoCo rollouts from this RLlib checkpoint.")
    args = parser.parse_args()

    if args.checkpoint_interval <= 0:
        parser.error("--checkpoint-interval must be positive")
    if args.rollout_checkpoint and args.viewer_checkpoint:
        parser.error("use only one of --rollout-checkpoint and --viewer-checkpoint")

    main(
        run_dir=args.run_dir,
        checkpoint_interval=args.checkpoint_interval,
        rollout_checkpoint=args.rollout_checkpoint,
        viewer_checkpoint=args.viewer_checkpoint,
    )