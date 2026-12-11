#!/usr/bin/env python3

#
# @brief Cooperative multi-agent SAC (MASAC, via BenchMARL) training for a grid
#        formation of CarsysTrack cars (mbmadcar.carsys_track_zoo).
#
# Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
#
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE. See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

import argparse
import copy
import time
import types
from collections import deque
from pathlib import Path
from typing import Callable, Dict, List, Optional

import imageio
import mujoco
import numpy as np
import torch
from torchrl.data import Composite
from torchrl.envs import EnvBase
from torchrl.envs.libs.pettingzoo import PettingZooWrapper
from torchrl.envs.transforms import MultiStepTransform
from torchrl.envs.utils import ExplorationType, set_exploration_type
from torchrl.objectives import ValueEstimators

from benchmarl.algorithms import IsacConfig
from benchmarl.environments.common import TaskClass
from benchmarl.experiment import Callback, Experiment, ExperimentConfig
from benchmarl.models.mlp import MlpConfig
from benchmarl.utils import DEVICE_TYPING

from mbmadcar.carsys_track_zoo import CarsysTrackZooEnv, DEFAULT_NUM_CARS
from mbmadcar.madsystem_sb3 import _sanitize_video_frames
from carparameters import CarParameters as p

GROUP = "car"
DEFAULT_SAVE_FOLDER = "runs/masac"
# local, repo-tracked copies of the benchmarl package's conf/algorithm/masac.yaml,
# conf/model/layers/mlp.yaml and conf/experiment/base_experiment.yaml defaults
HYPERPARAMS_DIR = Path(__file__).resolve().parent.parent / "hyperparams" / "masac"
DEFAULT_ALGORITHM_YAML = HYPERPARAMS_DIR / "algorithm.yaml"
DEFAULT_MODEL_YAML = HYPERPARAMS_DIR / "model.yaml"
DEFAULT_EXPERIMENT_YAML = HYPERPARAMS_DIR / "experiment.yaml"


class CarsysTrackZooTask(TaskClass):
    """
    BenchMARL task wrapping mbmadcar.carsys_track_zoo.CarsysTrackZooEnv (a flexible
    number of independent, non-colliding CarsysTrack cars cooperating to hold a
    rectangular grid formation moving along the track).
    """

    def get_env_fun(
        self,
        num_envs: int,
        continuous_actions: bool,
        seed: Optional[int],
        device: DEVICE_TYPING,
    ) -> Callable[[], EnvBase]:
        config = copy.deepcopy(self.config)

        def make_env() -> EnvBase:
            pz_env = CarsysTrackZooEnv(
                num_cars=config.get("num_cars", DEFAULT_NUM_CARS),
                track_file=config.get("track_file"),
                delaysteps=config.get("delaysteps"),
            )
            return PettingZooWrapper(
                env=pz_env,
                categorical_actions=True,
                device=device,
                seed=seed,
                group_map={GROUP: pz_env.possible_agents},
                return_state=False,
            )

        return make_env

    def supports_continuous_actions(self) -> bool:
        return True

    def supports_discrete_actions(self) -> bool:
        return False

    def has_render(self, env: EnvBase) -> bool:
        return False

    def max_steps(self, env: EnvBase) -> int:
        return self.config.get("max_steps", 200)

    def group_map(self, env: EnvBase) -> Dict[str, List[str]]:
        return env.group_map

    def state_spec(self, env: EnvBase) -> Optional[Composite]:
        return None

    def action_mask_spec(self, env: EnvBase) -> Optional[Composite]:
        return None

    def observation_spec(self, env: EnvBase) -> Composite:
        observation_spec = env.observation_spec.clone()
        for group in self.group_map(env):
            group_obs_spec = observation_spec[group]
            for key in list(group_obs_spec.keys()):
                if key != "observation":
                    del group_obs_spec[key]
        return observation_spec

    def info_spec(self, env: EnvBase) -> Optional[Composite]:
        return None

    def action_spec(self, env: EnvBase) -> Composite:
        return env.full_action_spec

    @staticmethod
    def env_name() -> str:
        return "carsys_track_zoo"


# def _draw_zoo_frame(viewer, zoo_env: CarsysTrackZooEnv):
#     """Paint the shared track and every car of a CarsysTrackZooEnv into one viewer/scene."""
#     viewer.user_scn.ngeom = 0
#     zoo_env.track.render(viewer)
#     for agent in zoo_env.possible_agents:
#         zoo_env.envs[agent].render(mode="human", viewer=viewer)
#     try:
#         viewer.sync()
#     except Exception:
#         pass


def save_masac_checkpoint_video(
    experiment: Experiment,
    out_path: str | Path,
    n_steps: int = 300,
    fps: int = 20,
    width: int = 640,
    height: int = 480,
) -> Path:
    """Roll out `experiment.policy` deterministically on the test env and save an MP4.

    Mirrors madsystem_sb3.save_policy_video: builds a headless MuJoCo renderer (so export
    works without a live viewer) and reuses its frame-sanitizing helper. The multi-car scene
    is drawn by `_draw_zoo_frame`, which reuses CarsysTrackZooEnv/CarsysTrackEnv's own render().
    """
    out_path = Path(out_path)
    out_path.parent.mkdir(parents=True, exist_ok=True)

    zoo_env = experiment.test_env.base_env._env  # raw CarsysTrackZooEnv (shares state with test_env)
    track = zoo_env.track

    model_xml = '<mujoco><visual><global offheight="%d" offwidth="%d"/></visual></mujoco>' % (height, width)
    mj_model = mujoco.MjModel.from_xml_string(model_xml)
    data = mujoco.MjData(mj_model)
    renderer = mujoco.Renderer(mj_model, height=height, width=width)
    fake_viewer = types.SimpleNamespace(user_scn=renderer.scene, sync=lambda: None)

    all_points = np.vstack((track.left_points, track.right_points))
    center = all_points.mean(axis=0)
    extent = np.max(np.linalg.norm(all_points - center, axis=1))
    cam = mujoco.MjvCamera()
    cam.lookat[:] = [center[0], center[1], 0.0]
    cam.distance = 2.0 * extent
    cam.elevation = -90.0
    cam.azimuth = 90.0
    opt = mujoco.MjvOption()

    frames = []

    def callback(env, td):
        mujoco.mjv_updateScene(mj_model, data, opt, None, cam, mujoco.mjtCatBit.mjCAT_ALL, renderer.scene)
        renderer.scene.ngeom = 0
        fake_viewer.user_scn.ngeom = 0
        zoo_env.render(fake_viewer)
        frames.append(renderer.render().copy())

    try:
        with torch.no_grad(), set_exploration_type(ExplorationType.DETERMINISTIC):
            experiment.test_env.rollout(
                max_steps=n_steps,
                policy=experiment.policy,
                callback=callback,
                auto_cast_to_device=True,
                break_when_any_done=False,
            )
    finally:
        renderer.close()

    frames = _sanitize_video_frames(frames)
    with imageio.get_writer(out_path, format="FFMPEG", codec="libx264", fps=fps) as video:
        for frame in frames:
            video.append_data(frame)

    return out_path


class VideoCheckpointCallback(Callback):
    """Save a rollout MP4 every `video_interval` collected frames, alongside checkpoints.

    Videos are written to `<experiment.folder_name>/videos/`, resolved lazily on first use
    since `folder_name` is only assigned once the experiment has finished its own setup.
    """

    def __init__(self, video_interval: int, video_steps: int = 300, fps: int = 20):
        super().__init__()
        self.video_interval = video_interval
        self.video_steps = video_steps
        self.fps = fps

    def on_batch_collected(self, batch):
        frames = self.experiment.total_frames
        if self.video_interval > 0 and frames % self.video_interval == 0:
            video_dir = self.experiment.folder_name / "videos"
            video_dir.mkdir(parents=True, exist_ok=True)
            video_path = video_dir / f"masac_checkpoint_{frames:08d}.mp4"
            try:
                save_masac_checkpoint_video(self.experiment, video_path, n_steps=self.video_steps, fps=self.fps)
                print(f"Saved video: {video_path}")
            except Exception as exc:
                print(f"Warning: checkpoint video export failed at frame {frames}: {exc}")


def render_masac_checkpoint(
    checkpoint_path: str | Path,
    out_path: str | Path | None = None,
    n_steps: int = 300,
    fps: int = 20,
) -> Path:
    """Reload a saved MASAC checkpoint (.pt, next to a config.pkl) and export a rollout MP4."""
    checkpoint_path = Path(checkpoint_path)
    if out_path is None:
        out_path = checkpoint_path.with_suffix(".mp4")
    experiment = Experiment.reload_from_file(str(checkpoint_path))
    try:
        video_path = save_masac_checkpoint_video(experiment, out_path, n_steps=n_steps, fps=fps)
    finally:
        experiment.close()
    print(f"Checkpoint rollout video saved to {video_path}")
    return video_path


def _format_stats_table(sections: Dict[str, Dict[str, object]]) -> str:
    """Render nested {section: {key: value}} dicts as an SB3-style ASCII box."""
    rows = []
    for section, kv in sections.items():
        rows.append((f"{section}/", ""))
        for key, value in kv.items():
            value_str = f"{value:.3g}" if isinstance(value, float) else str(value)
            rows.append((f"   {key}", value_str))
    key_width = max(len(k) for k, _ in rows)
    val_width = max(len(v) for _, v in rows)
    line = "-" * (key_width + val_width + 7)
    lines = [line]
    for key, value in rows:
        lines.append(f"| {key.ljust(key_width)} | {value.ljust(val_width)} |")
    lines.append(line)
    return "\n".join(lines)


class ConsoleStatsCallback(Callback):
    """Print an SB3-style stdout stats table (rollout/time/train sections) every iteration.

    Mirrors the table SB3's `verbose=1` prints (ep_len_mean, ep_rew_mean, fps, episodes,
    total_timesteps, actor_loss, critic_loss, ent_coef, ent_coef_loss, learning_rate,
    n_updates), computed from the collected batch (`on_batch_collected`) and the training
    losses (`on_train_end`) instead of relying on BenchMARL's wandb/csv/tensorboard loggers.
    """

    def __init__(self, window: int = 100):
        super().__init__()
        self.window = window
        self._episode_rewards = deque(maxlen=window)
        self._episode_lengths = deque(maxlen=window)
        self._n_episodes = 0
        self._n_updates = 0
        self._start_time = time.time()
        self._loss_stats: Dict[str, float] = {}

    def on_batch_collected(self, batch):
        exp = self.experiment
        global_done = batch.get(("next", "done")).squeeze(-1).bool()
        n_finished = int(global_done.sum().item())
        if n_finished > 0:
            group_rewards = [
                batch.get(("next", group, "episode_reward")).mean(-2)[global_done].squeeze(-1)
                for group in exp.group_map
                if batch.get(("next", group, "episode_reward"), None) is not None
            ]
            if group_rewards:
                rewards = torch.stack(group_rewards, dim=0).mean(0)
                ep_len = batch.numel() / n_finished
                for r in rewards.tolist():
                    self._episode_rewards.append(r)
                    self._episode_lengths.append(ep_len)
                self._n_episodes += n_finished

    def on_train_end(self, training_td, group: str):
        self._n_updates += training_td.batch_size[0]
        for key in ("loss_actor", "loss_qvalue", "loss_alpha", "alpha", "entropy"):
            value = training_td.get(key, None)
            if value is not None:
                self._loss_stats[key] = float(value.mean().item())

        exp = self.experiment
        fps = int(exp.total_frames / max(time.time() - self._start_time, 1e-8))
        table = _format_stats_table(
            {
                "rollout": {
                    "ep_len_mean": (sum(self._episode_lengths) / len(self._episode_lengths)) if self._episode_lengths else float("nan"),
                    "ep_rew_mean": (sum(self._episode_rewards) / len(self._episode_rewards)) if self._episode_rewards else float("nan"),
                },
                "time": {
                    "episodes": self._n_episodes,
                    "fps": fps,
                    "time_elapsed": int(time.time() - self._start_time),
                    "total_timesteps": exp.total_frames,
                },
                "train": {
                    "actor_loss": self._loss_stats.get("loss_actor", float("nan")),
                    "critic_loss": self._loss_stats.get("loss_qvalue", float("nan")),
                    "ent_coef": self._loss_stats.get("alpha", float("nan")),
                    "ent_coef_loss": self._loss_stats.get("loss_alpha", float("nan")),
                    "learning_rate": exp.config.lr,
                    "n_updates": self._n_updates,
                },
            }
        )
        print(table)


def configure_n_step_returns(experiment: Experiment, n_steps: Optional[int] = None) -> int:
    """Bootstrap Q-targets from `n_steps` steps ahead instead of 1, mirroring
    madsystem_sb3.py's `SAC(n_steps=delaysteps+1)`: the action-delay FIFO means a control
    input only affects the vehicle state `delaysteps` steps later, so a plain 1-step TD
    target is fairly uninformative about it.

    Must be called after the Experiment is built (replay buffers/losses only exist post
    `_setup()`) and before `experiment.run()`. If `n_steps` is None, it defaults to the live
    env's `delaysteps + 1`.
    """
    if n_steps is None:
        zoo_env = experiment.test_env.base_env._env
        delaysteps = next(iter(zoo_env.envs.values())).vehdyn.delaysteps
        n_steps = delaysteps + 1
    if n_steps > 1:
        gamma = experiment.config.gamma
        for group in experiment.group_map:
            experiment.replay_buffers[group].append_transform(
                MultiStepTransform(n_steps=n_steps, gamma=gamma, reward_keys=[(group, "reward")])
            )
            # rewards are now pre-summed n_steps ahead, so the bootstrap discount is gamma**n_steps
            loss = experiment.losses[group]
            loss.make_value_estimator(ValueEstimators.TD0, gamma=gamma**n_steps)
            # MultiStepTransform only ever writes the (root-level, non-agent) "steps_to_next_obs"
            # key, which can't broadcast against our per-agent reward tensor; point the value
            # estimator at a key that never exists so it falls back to the plain gamma above
            # instead of trying (and failing) to further scale it per-sample.
            loss.value_estimator.set_keys(steps_to_next_obs=(group, "_unused_steps_to_next_obs"))
    return n_steps


def make_experiment(
    num_cars: int = DEFAULT_NUM_CARS,
    track_file: Optional[str] = None,
    max_steps: int = 200,
    max_n_frames: int = 1_000_000,
    seed: int = 0,
    device: str = "cpu",
    save_folder: Optional[str] = DEFAULT_SAVE_FOLDER,
    checkpoint_interval: Optional[int] = None,
    video_steps: int = 300,
    video_fps: int = round(1.0 / p.dt),
    algorithm_yaml: Optional[str] = DEFAULT_ALGORITHM_YAML,
    model_yaml: Optional[str] = DEFAULT_MODEL_YAML,
    experiment_yaml: Optional[str] = DEFAULT_EXPERIMENT_YAML,
    delaysteps: Optional[int] = None,
    n_steps: Optional[int] = -1,
) -> Experiment:
    """Build a BenchMARL Experiment training cooperative MASAC on CarsysTrackZooEnv.

    n_steps: n-step return length for the Q-target (see configure_n_step_returns()); -1
    (default) auto-picks delaysteps+1 like madsystem_sb3.py's SAC(n_steps=...), 1 disables it.
    """
    task = CarsysTrackZooTask(
        name="carsys_track_zoo",
        config={
            "num_cars": num_cars,
            "track_file": track_file,
            "max_steps": max_steps,
            "delaysteps": delaysteps,
        },
    )

    algorithm_config = IsacConfig.get_from_yaml(str(algorithm_yaml) if algorithm_yaml else None)
    # fully cooperative: one shared team reward, so a single team-wide critic helps
    #algorithm_config.share_param_critic = True

    model_config = MlpConfig.get_from_yaml(str(model_yaml) if model_yaml else None)

    experiment_config = ExperimentConfig.get_from_yaml(str(experiment_yaml) if experiment_yaml else None)
    experiment_config.sampling_device = device
    experiment_config.train_device = device
    experiment_config.buffer_device = device
    experiment_config.max_n_frames = max_n_frames
    experiment_config.off_policy_collected_frames_per_batch = num_cars * max_steps
    experiment_config.evaluation_interval = experiment_config.off_policy_collected_frames_per_batch
    experiment_config.evaluation_episodes = 4
    experiment_config.render = False
    #experiment_config.loggers = []
    experiment_config.create_json = False
    experiment_config.save_folder = save_folder
    experiment_config.checkpoint_interval = (
        checkpoint_interval if checkpoint_interval is not None else experiment_config.off_policy_collected_frames_per_batch * 10
    )
    experiment_config.checkpoint_at_end = True

    callbacks = [ConsoleStatsCallback()]
    if save_folder is not None:
        # BenchMARL's _setup_name() does `save_folder.mkdir(parents=False)`, so the parent
        # must already exist.
        Path(save_folder).mkdir(parents=True, exist_ok=True)
        # export a video into <experiment_folder>/videos every checkpoint, mirroring
        # madsystem_sb3.CheckpointVideoCallback
        callbacks.append(
            VideoCheckpointCallback(
                video_interval=experiment_config.checkpoint_interval,
                video_steps=round(max_steps * experiment_config.evaluation_episodes),
                fps=video_fps,
            )
        )

    experiment = Experiment(
        task=task,
        algorithm_config=algorithm_config,
        model_config=model_config,
        seed=seed,
        config=experiment_config,
        callbacks=callbacks,
    )
    configure_n_step_returns(experiment, n_steps=None if n_steps == -1 else n_steps)
    return experiment


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Cooperative MASAC training for a CarsysTrack car grid formation.")
    parser.add_argument("--num-cars", type=int, default=DEFAULT_NUM_CARS, help="Number of cars.")
    parser.add_argument("--track-file", type=str, default=None, help="Track YAML file (default track if omitted).")
    parser.add_argument("--max-steps", type=int, default=200, help="Max steps per episode.")
    parser.add_argument("--max-n-frames", type=int, default=1_000_000, help="Total training frames.")
    parser.add_argument("--seed", type=int, default=0)
    parser.add_argument("--device", type=str, default="cpu")
    parser.add_argument("--save-folder", type=str, default=DEFAULT_SAVE_FOLDER, help="Root folder for checkpoints/videos.")
    parser.add_argument("--video-steps", type=int, default=300, help="Rollout length (steps) for checkpoint videos.")
    parser.add_argument("--video-fps", type=int, default=round(1.0 / p.dt), help="Video frame rate.")
    parser.add_argument("--render-checkpoint", type=str, default=None, help="Skip training; render an MP4 from this checkpoint .pt file.")
    parser.add_argument("--algorithm-yaml", type=str, default=str(DEFAULT_ALGORITHM_YAML), help="MasacConfig yaml (hyperparams/masac/algorithm.yaml).")
    parser.add_argument("--model-yaml", type=str, default=str(DEFAULT_MODEL_YAML), help="MlpConfig yaml (hyperparams/masac/model.yaml).")
    parser.add_argument("--experiment-yaml", type=str, default=str(DEFAULT_EXPERIMENT_YAML), help="ExperimentConfig yaml (hyperparams/masac/experiment.yaml).")
    parser.add_argument("--delaysteps", type=int, default=None, help="Number of delay steps for the car dynamics.")
    parser.add_argument("--n-steps", type=int, default=-1, help="n-step return length for the Q-target; -1 auto-picks delaysteps+1, 1 disables it.")
    args = parser.parse_args()

    if args.render_checkpoint is not None:
        render_masac_checkpoint(args.render_checkpoint, n_steps=args.video_steps, fps=args.video_fps)
    else:
        experiment = make_experiment(
            num_cars=args.num_cars,
            track_file=args.track_file,
            max_steps=args.max_steps,
            max_n_frames=args.max_n_frames,
            seed=args.seed,
            device=args.device,
            save_folder=args.save_folder,
            video_steps=args.video_steps,
            video_fps=args.video_fps,
            algorithm_yaml=args.algorithm_yaml,
            model_yaml=args.model_yaml,
            experiment_yaml=args.experiment_yaml,
            delaysteps=args.delaysteps,
            n_steps=args.n_steps,
        )
        experiment.run()
