import argparse
from pathlib import Path

import imageio
import numpy as np
import torch
from torch.utils.tensorboard import SummaryWriter

import ray
from ray.tune.registry import register_env
from ray.rllib.algorithms.algorithm import Algorithm
from ray.rllib.algorithms.dreamerv3.dreamerv3 import DreamerV3Config

from mbmadcar.carparameters import CarParameters
from mbmadcar.carsys_track_zoo import CarsysTrackZooVectorEnv, DEFAULT_NUM_CARS
from mbmadcar.madsystem_sb3 import _sanitize_video_frames

# Number of cars trained together (one physically-interacting team). Every car keeps
# its own observation/reward/action (no sharing) - see CarsysTrackZooVectorEnv - but
# RLlib presents the team as a single vectorized env with `num_envs == NUM_CARS`, so
# ONE shared DreamerV3 RLModule (world model/actor/critic) is applied identically to
# every car's row, each with its own recurrent state. This is what gives "individual
# reward/observation/action per car, shared network parameters across cars" without
# needing RLlib's (currently unsupported-by-DreamerV3) multi-agent policy-mapping API.
NUM_CARS = DEFAULT_NUM_CARS

TARGET_ENV_STEPS = 1_000_000
DEFAULT_RUN_DIR = Path("runs") / "dreamer4"
DEFAULT_CHECKPOINT_INTERVAL = 1_000
DEFAULT_VIEWER_EPISODES = 10
DEFAULT_VIEWER_SEED = 0
EVALUATION_INTERVAL = 100

# CarsysTrack truncates each episode at vehdyn.t > 5.0s.
_EPISODE_STEPS = int(round(5.0 / CarParameters().dt))
_VIDEO_FPS = round(1.0 / CarParameters().dt)


def make_carsys_track_zoo_env(env_config):
    """Build the shared-team vector env (one row per car, all physically interacting).

    RLlib calls this both as a plain single-env factory and - since it also declares a
    `vector_entry_point` for any registered env - with an extra `num_envs` key added to
    `env_config`. That value must equal NUM_CARS; enforce it via
    `num_envs_per_env_runner=NUM_CARS` in the AlgorithmConfig.
    """
    num_envs = env_config.get("num_envs")
    if num_envs is not None and num_envs != NUM_CARS:
        raise ValueError(f"num_envs_per_env_runner must equal NUM_CARS ({NUM_CARS}), got {num_envs}")
    return CarsysTrackZooVectorEnv(
        num_cars=NUM_CARS,
        track_file=env_config.get("track_file"),
        delaysteps=env_config.get("delaysteps"),
        render_mode=env_config.get("render_mode"),
        scripted_prob=env_config.get("scripted_prob", 0.0),
    )

register_env("carsys_track_zoo_env", make_carsys_track_zoo_env)
register_env("carsys_track_zoo_eval_env", make_carsys_track_zoo_env)


def record_zoo_checkpoint_video(algo, checkpoint_path: Path, scripted_prob: float=0.0, n_steps: int = _EPISODE_STEPS, fps: int = _VIDEO_FPS,
                                delaysteps: int | None = None) -> Path:
    """Roll out the shared-parameter Dreamer policy on a fresh 4-car team and save one MP4.

    Runs entirely locally (no Ray evaluation workers, no RecordVideo/staging-dir
    plumbing): every car's recurrent state is tracked in its own batch row, and the
    single shared RLModule is applied identically to all rows, matching training.
    """
    module = algo.get_module()
    module.eval()
    device = next(module.parameters()).device



    env = CarsysTrackZooVectorEnv(num_cars=NUM_CARS, scripted_prob=scripted_prob, render_mode="rgb_array", delaysteps=delaysteps)
    observations, _ = env.reset(seed=0)
    state = {
        key: value.unsqueeze(0).expand(NUM_CARS, *value.shape).clone().to(device)
        for key, value in module.get_initial_state().items()
    }
    is_first = torch.ones(NUM_CARS, dtype=torch.float32, device=device)

    frames = [env.render()]
    try:
        with torch.inference_mode():
            for _ in range(n_steps):
                observation_tensor = torch.as_tensor(
                    np.asarray(observations, dtype=np.float32), device=device
                ).unsqueeze(1)  # (NUM_CARS, T=1, obs_dim)
                action, state = module.dreamer_model.forward_inference(
                    observations=observation_tensor,
                    previous_states=state,
                    is_first=is_first,
                )
                observations, _, terminated, truncated, _ = env.step(action.cpu().numpy())
                frames.append(env.render())
                is_first = torch.zeros(NUM_CARS, dtype=torch.float32, device=device)
                if terminated.any() or truncated.any():
                    break
    finally:
        env.close()

    video_dir = checkpoint_path / "videos"
    video_dir.mkdir(parents=True, exist_ok=True)
    out_path = video_dir / f"{checkpoint_path.name}-zoo-rollout.mp4"
    frames = _sanitize_video_frames(frames)
    with imageio.get_writer(out_path, format="FFMPEG", codec="libx264", fps=fps) as video:
        for frame in frames:
            video.append_data(frame)
    return out_path


def view_checkpoint_rollouts(algo, episode_count: int, seed: int, scripted_prob: float=0.0,
                             delaysteps: int | None = None) -> None:
    """Display deterministic Dreamer rollouts of the whole 4-car team, live, in MuJoCo."""
    module = algo.get_module()
    module.eval()
    device = next(module.parameters()).device
    if device.type == "cpu":
        torch.set_num_threads(1)
    dreamer_model = module.dreamer_model

    for env_runner_group in (algo.env_runner_group, algo.eval_env_runner_group):
        if env_runner_group is not None:
            env_runner_group.foreach_env_runner(
                lambda env_runner: env_runner.stop(),
                local_env_runner=False,
                healthy_only=False,
            )

    env = CarsysTrackZooVectorEnv(num_cars=NUM_CARS, scripted_prob=scripted_prob, render_mode=None, delaysteps=delaysteps)
    try:
        for episode_index in range(episode_count):
            observations, _ = env.reset(seed=seed + episode_index)
            state = {
                key: value.unsqueeze(0).expand(NUM_CARS, *value.shape).clone().to(device)
                for key, value in module.get_initial_state().items()
            }
            is_first = torch.ones(NUM_CARS, dtype=torch.float32, device=device)
            episode_rewards = np.zeros(NUM_CARS, dtype=np.float64)
            episode_steps = 0
            env.render()
            viewer = env.zoo._viewer

            while viewer.is_running():
                observation_tensor = torch.as_tensor(
                    np.asarray(observations, dtype=np.float32), device=device
                ).unsqueeze(1)
                with torch.inference_mode():
                    action, state = dreamer_model.forward_inference(
                        observations=observation_tensor,
                        previous_states=state,
                        is_first=is_first,
                    )
                observations, rewards, terminated, truncated, _ = env.step(action.cpu().numpy())
                episode_rewards += rewards
                episode_steps += 1
                env.render()
                is_first = torch.zeros(NUM_CARS, dtype=torch.float32, device=device)

                if terminated.any() or truncated.any():
                    break

            if not viewer.is_running():
                break
            print(
                f"Viewer episode {episode_index + 1}/{episode_count} | "
                f"Mean reward: {episode_rewards.mean():.1f}, Steps: {episode_steps}"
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
    scripted_prob: float,
    delaysteps: int | None,
):
    run_dir = run_dir.resolve()
    checkpoint_dir = run_dir / "checkpoints"
    tensorboard_dir = run_dir / "tensorboard"

    if viewer_checkpoint:
        viewer_checkpoint_path = Path(viewer_checkpoint).resolve()
        ray.init(ignore_reinit_error=True)
        algo = Algorithm.from_checkpoint(viewer_checkpoint_path)
        try:
            view_checkpoint_rollouts(algo, scripted_prob=scripted_prob, 
                                     episode_count=DEFAULT_VIEWER_EPISODES, 
                                     seed=DEFAULT_VIEWER_SEED,
                                     delaysteps=delaysteps)
        finally:
            algo.stop()
            ray.shutdown()
        return

    if rollout_checkpoint:
        rollout_checkpoint_path = Path(rollout_checkpoint).resolve()
        ray.init(ignore_reinit_error=True)
        algo = Algorithm.from_checkpoint(rollout_checkpoint_path)
        try:
            video_path = record_zoo_checkpoint_video(algo, 
                                                     rollout_checkpoint_path, 
                                                     scripted_prob=scripted_prob,
                                                     delaysteps=delaysteps)
            print(f"Saved checkpoint rollout video: {video_path}")
        finally:
            algo.stop()
            ray.shutdown()
        return

    checkpoint_dir.mkdir(parents=True, exist_ok=True)
    tensorboard_dir.mkdir(parents=True, exist_ok=True)
    ray.init(ignore_reinit_error=True)

    config = (
        DreamerV3Config()
        .environment(env="carsys_track_zoo_env", env_config={"scripted_prob": scripted_prob,
                                                             "delaysteps": delaysteps,  # No action delay during training
        })
        .training(
            model_size="S",
            training_ratio=1024,
            #horizon_H=40,
            batch_size_B=64,            
        )
        .reporting(
            report_dream_data=False,
            report_images_and_videos=False,
        )
        .env_runners(
            num_env_runners=2,
            # Must equal NUM_CARS: each env-runner builds one 4-car team; every row
            # (car) shares the exact same RLModule instance/parameters.
            num_envs_per_env_runner=NUM_CARS,
            # RLlib defaults to "sync" (N independent gymnasium.Env copies); our env
            # creator instead returns one already-vectorized VectorEnv of NUM_CARS
            # physically-interacting rows, which requires "vector_entry_point".
            gym_env_vectorize_mode="vector_entry_point",
        )
        .learners(
            num_learners=1,
            num_gpus_per_learner=1,
        )
        .evaluation(
            evaluation_interval=EVALUATION_INTERVAL,
            evaluation_duration=NUM_CARS * 2,
            evaluation_duration_unit="episodes",
            evaluation_sample_timeout_s=300,
            evaluation_config=DreamerV3Config.overrides(
                env="carsys_track_zoo_eval_env",
                env_config={"scripted_prob": scripted_prob},
                explore=False,  # Evaluate deterministically
            ),
        )
    )

    algo = config.build()
    tensorboard = SummaryWriter(log_dir=str(tensorboard_dir))
    tensorboard.add_text(
        "run/config",
        f"algorithm: DreamerV3\nnum_cars: {NUM_CARS}\ntarget_env_steps: {TARGET_ENV_STEPS}\n"
        f"checkpoint_interval: {checkpoint_interval}",
    )

    print(f"\n--- Training DreamerV3 on carsys_track_zoo (num_cars={NUM_CARS}, shared parameters) ---")
    next_checkpoint_steps = checkpoint_interval
    last_checkpoint_steps = None
    try:
        for i in range(1, 100001):
            result = algo.train()

            train_metrics = result.get("env_runners", {})
            env_steps = train_metrics.get("num_env_steps_sampled_lifetime", 0)
            evaluation_result = result.get("evaluation")
            eval_metrics = (evaluation_result or {}).get("env_runners", {})
            eval_reward = eval_metrics.get("episode_return_mean", None)
            eval_len = eval_metrics.get("episode_len_mean", None)
            evaluation_complete = eval_reward is not None and np.isfinite(eval_reward)

            if evaluation_complete:
                print(
                    f"Iteration {i:05d} | Env steps: {env_steps:>8.0f} | "
                    f"Evaluation Status -> Reward: {eval_reward:.1f}, Steps: {eval_len:.1f}"
                )
            for metric_name, metric_value in scalar_metrics(result).items():
                tensorboard.add_scalar(metric_name, metric_value, global_step=int(env_steps))
            tensorboard.flush()

            if env_steps >= next_checkpoint_steps and evaluation_complete:
                checkpoint_path = checkpoint_dir / f"checkpoint_iteration_{i:05d}"
                checkpoint = algo.save(checkpoint_dir=str(checkpoint_path))
                video_path = record_zoo_checkpoint_video(algo, checkpoint_path, delaysteps=delaysteps)
                print(
                    f"Saved checkpoint: {checkpoint.checkpoint.path} | "
                    f"Eval reward: {eval_reward:.1f} | Video: {video_path}"
                )
                last_checkpoint_steps = env_steps
                while next_checkpoint_steps <= env_steps:
                    next_checkpoint_steps += checkpoint_interval

            if env_steps >= TARGET_ENV_STEPS:
                break

        if env_steps != last_checkpoint_steps:
            checkpoint_path = checkpoint_dir / f"checkpoint_iteration_{i:05d}"
            checkpoint = algo.save(checkpoint_dir=str(checkpoint_path))
            video_path = record_zoo_checkpoint_video(algo, checkpoint_path)
            print(f"Saved final checkpoint: {checkpoint.checkpoint.path} | Video: {video_path}")
    finally:
        tensorboard.close()
        algo.stop()
        ray.shutdown()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description="Train DreamerV3 (shared parameters) on a 4-car CarsysTrackZoo team, "
        "or render a saved checkpoint rollout."
    )
    parser.add_argument("--run-dir", type=Path, default=DEFAULT_RUN_DIR, help="Root folder for checkpoints and videos.")
    parser.add_argument("--checkpoint-interval", type=int, default=DEFAULT_CHECKPOINT_INTERVAL, help="Save a checkpoint every N environment steps.")
    parser.add_argument("--rollout-checkpoint", type=str, default=None, help="Skip training and render a rollout video from this RLlib checkpoint.")
    parser.add_argument("--viewer-checkpoint", type=str, default=None, help="Skip training and show randomized live MuJoCo rollouts from this RLlib checkpoint.")
    parser.add_argument("--scripted-prob", type=float, default=0.0, help="Probability that any given car is classically path-follow-controlled (not Dreamer-controlled) for a given episode.")
    parser.add_argument("--delaysteps", type=int, default=None, help="Number of steps to delay each action by.")

    args = parser.parse_args()

    if args.checkpoint_interval <= 0:
        parser.error("--checkpoint-interval must be positive")
    if args.rollout_checkpoint and args.viewer_checkpoint:
        parser.error("use only one of --rollout-checkpoint and --viewer-checkpoint")
    if not 0.0 <= args.scripted_prob <= 1.0:
        parser.error("--scripted-prob must be between 0.0 and 1.0")

    main(
        run_dir=args.run_dir,
        checkpoint_interval=args.checkpoint_interval,
        rollout_checkpoint=args.rollout_checkpoint,
        viewer_checkpoint=args.viewer_checkpoint,
        scripted_prob=args.scripted_prob,
        delaysteps=args.delaysteps,
    )
