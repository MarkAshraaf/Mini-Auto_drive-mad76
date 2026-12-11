#!/usr/bin/env python3

#
# @brief Training loop for MAD car system using SB3 SAC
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
from math import gamma
import os
from pathlib import Path

import numpy as np
import torch
from gymnasium.wrappers import RecordVideo

from stable_baselines3 import SAC
from stable_baselines3.common.callbacks import (
    BaseCallback,
    EvalCallback,
    StopTrainingOnRewardThreshold,
)
from stable_baselines3.common.monitor import Monitor

from mbmadcar.carsys_track import CarsysTrack, CarsysTrackEnv, load_track


def make_env(track_file: str | None = None, x0=None, target_pos: tuple[float, float, float] | None = None, delaysteps: int | None = None):
    """Build the training environment for the MAD car on a given track.

    Stable-Baselines passes a wrapped environment object around during training, but the
    actual simulation logic lives in the underlying `CarsysTrack` instance. This helper
    creates that environment in the exact format expected by SAC. It uses the same
    `CarsysTrackEnv` registered as the Gymnasium/rl_zoo3 entry point "CarsysTrack-v0".
    """ 
    env = CarsysTrackEnv(track_file=track_file, x0=x0, target_pos=target_pos, delaysteps=delaysteps)
    monenv = Monitor(env)
    return monenv, env.track


def _unwrap_env(env):
    """Strip wrapper layers added by Gym / SB3 until we reach the real environment.

    In SB3, the training env is often a `DummyVecEnv`, a monitor wrapper, or another
    object that stores the real env under an `.env` attribute. The policy training code
    needs the actual `CarsysTrack` so it can access the underlying track, render the car,
    and reset/step the simulation without the wrappers in the way.

    This is what makes `save_policy_video()` work reliably even when the policy is trained
    with wrapped environments.
    """
    seen = set()
    while hasattr(env, "env") and id(env) not in seen:
        seen.add(id(env))
        env = env.env
    return env


def _coerce_frame(frame, fallback_shape=(480, 640, 3)):
    """Normalize arbitrary render outputs into a clean RGB uint8 array.

    MuJoCo / PIL / OpenCV / viewer backends can return frames with different shapes,
    dtypes, or channel counts. This helper prevents crashes during video export or debug
    rendering when one backend yields grayscale, RGBA, or a PIL image instead of a plain
    NumPy array.
    """
    if frame is None:
        return np.zeros(fallback_shape, dtype=np.uint8)

    try:
        if hasattr(frame, "convert"):
            frame = frame.convert("RGB")
        arr = np.asarray(frame)
    except Exception:
        return np.zeros(fallback_shape, dtype=np.uint8)

    if arr.size == 0:
        return np.zeros(fallback_shape, dtype=np.uint8)

    if arr.dtype == object:
        try:
            arr = np.asarray(arr.tolist(), dtype=np.uint8)
        except Exception:
            return np.zeros(fallback_shape, dtype=np.uint8)

    if arr.ndim == 2:
        arr = np.repeat(arr[:, :, None], 3, axis=2)
    elif arr.ndim == 3 and arr.shape[-1] == 1:
        arr = np.repeat(arr, 3, axis=-1)
    elif arr.ndim == 3 and arr.shape[-1] == 4:
        arr = arr[..., :3]

    if arr.ndim != 3 or arr.shape[-1] not in (3, 4):
        return np.zeros(fallback_shape, dtype=np.uint8)

    if arr.dtype != np.uint8:
        try:
            arr = arr.astype(np.uint8)
        except Exception:
            return np.zeros(fallback_shape, dtype=np.uint8)

    return arr


def _sanitize_video_frames(frames):
    """Keep only usable frames for video export; discard broken/empty ones."""
    clean = []
    for frame in frames:
        try:
            arr = _coerce_frame(frame)
        except Exception:
            continue
        clean.append(arr)
    if not clean:
        clean = [np.zeros((480, 640, 3), dtype=np.uint8)]
    return clean


def save_policy_video(model, env: CarsysTrack, out_path: str | Path, n_steps: int = 300, fps: int = 20):
    """Roll out a trained policy and save the result as an MP4 file.

    The rollout is deterministic (`model.predict(..., deterministic=True)`) so we can export
    a clean reference video of how the agent performs. Recording uses the environment's own
    "rgb_array" render mode (see CarsysTrack.render()) via gymnasium's RecordVideo wrapper,
    so it works headlessly without a live MuJoCo viewer.
    """
    out_path = Path(out_path)
    out_path.parent.mkdir(parents=True, exist_ok=True)

    real_env = _unwrap_env(env)
    previous_render_mode = real_env.render_mode
    real_env.render_mode = "rgb_array"

    # RecordVideo names files "{name_prefix}-step-{step_id}.mp4"; start_at-step-0 plus a
    # video_length cap gives one continuous clip spanning n_steps regardless of episode resets.
    recorder = RecordVideo(
        real_env,
        video_folder=str(out_path.parent),
        name_prefix=out_path.stem,
        step_trigger=lambda step: step == 0,
        video_length=n_steps,
        fps=fps,
        disable_logger=True,
    )

    obs, _ = recorder.reset()
    try:
        for _ in range(n_steps):
            try:
                action, _ = model.predict(obs, deterministic=True)
                obs, reward, terminated, truncated, info = recorder.step(action)
            except Exception as exc:
                print(f"Warning: policy rollout interrupted during video export: {exc}")
                break
            if terminated or truncated:
                obs, _ = recorder.reset()
    finally:
        recorder.close()
        real_env.render_mode = previous_render_mode

    recorded_path = out_path.parent / f"{out_path.stem}-step-0.mp4"
    if recorded_path.exists() and recorded_path != out_path:
        recorded_path.replace(out_path)

    return out_path


class CheckpointVideoCallback(BaseCallback):
    """Save regular checkpoints and a short rollout video during training.

    This callback is called by SB3 each time a training step is completed. It lets us export
    a model snapshot and verify the policy visually without restarting training or writing a
    separate script for every checkpoint.
    """

    def __init__(self, save_dir: str | Path, checkpoint_interval: int, video_steps: int = 300):
        super().__init__(verbose=1)
        self.save_dir = Path(save_dir)
        self.save_dir.mkdir(parents=True, exist_ok=True)
        self.checkpoint_interval = checkpoint_interval
        self.video_steps = video_steps

    def _on_step(self) -> bool:
        step_count = self.num_timesteps
        if step_count % self.checkpoint_interval == 0:
            model_path = self.save_dir / f"sac_checkpoint_{step_count:08d}.zip"
            self.model.save(str(model_path))
            env = _unwrap_env(self.training_env.envs[0])
            video_path = self.save_dir / f"sac_checkpoint_{step_count:08d}.mp4"
            try:
                video_result = save_policy_video(self.model, env, video_path, n_steps=self.video_steps)
            except Exception as exc:
                print(f"Warning: checkpoint video export failed at step {step_count}: {exc}")
                video_result = None
            print(f"Saved checkpoint: {model_path}")
            if video_result is not None:
                print(f"Saved video: {video_result}")
            else:
                print(f"Video export skipped for step {step_count}")
        return True



def train_sb3_sac(track_file: str | None = None, total_timesteps: int = 100_000, checkpoint_interval: int = 20_000, video_steps: int = 300, target_pos: tuple[float, float, float] | None = None,
                  delaysteps: int | None = None):
    """Train a Soft-Actor-Critic agent for the MAD track environment.

    The environment is wrapped by SB3 during training, but the underlying simulation is the
    same `CarsysTrack` instance created by `make_env()`. We save checkpoints periodically and
    also export short videos so the learning progress is easy to inspect.
    """
    env, _ = make_env(track_file, target_pos=target_pos, delaysteps=delaysteps)
    train_dir = Path("runs") / "sb3"
    train_dir.mkdir(parents=True, exist_ok=True)

    policy_kwargs = dict(
        activation_fn=torch.nn.ReLU,
        net_arch=dict(pi=[256, 256, 128], qf=[256, 256, 128]),  # Custom actor (pi) and critic (qf) layers
    )

    model = SAC(
        "MlpPolicy",
        env,
        ###
        # python -m rl_zoo3.train --algo sac --env CarsysTrack-v0     --gym-packages mbmadcar.carsys_track -conf hyperparams/sac.yml     -optimize --n-trials 100 --n-jobs 4 --sampler tpe --pruner median
        # but does not work
        # gamma=1.0 - 0.014204368265153401,  # 0.9857956
        # batch_size=2**7,                   # 128
        # learning_rate=8.5e-4,              
        # train_freq=9,                      
        # gradient_steps=9,                  # often scaled with train_freq
        # tau=0.001,
        # policy_kwargs=dict(
        #     net_arch=dict(pi=[64, 64], qf=[64, 64])  # 'small' architecture mapping
        # ),
        ### manual working configuration
        n_steps=env.unwrapped.vehdyn.delaysteps + 1,  # ensure at least one step for delayed action
        gamma=0.99,
        batch_size=256, 
        learning_rate=3e-4,
        train_freq=1,
        gradient_steps=1,                
        tau=0.005,
        policy_kwargs=policy_kwargs,
        buffer_size=200_000,
        ent_coef="auto",
        target_update_interval=1,
        tensorboard_log=str(train_dir),     
        verbose=1,
    )

    callback = CheckpointVideoCallback(train_dir / "checkpoints", checkpoint_interval, video_steps=video_steps)

    stop_on_reward = StopTrainingOnRewardThreshold(
        reward_threshold=1000.0, #8.5,
        verbose=1,
    )

    eval_callback = EvalCallback(
        eval_env=env,
        eval_freq=10_000,
        n_eval_episodes=50,
        deterministic=True,
        best_model_save_path="runs/sb3/best_model",
        log_path="runs/sb3/evaluations",
        callback_after_eval=stop_on_reward,
        verbose=1
    )

    model.learn(total_timesteps=total_timesteps, callback=[callback, eval_callback], progress_bar=True)

    final_path = train_dir / f"sac_final_{total_timesteps}.zip"
    model.save(str(final_path))
    print(f"Final model saved to {final_path}")

    video_path = train_dir / "checkpoints" / f"sac_final_{total_timesteps}.mp4"
    save_policy_video(model, env, video_path, n_steps=video_steps)
    print(f"Final video saved to {video_path}")
    return model


def rollout_sb3_sac(
    model_path: str | Path,
    track_file: str | None = None,
    target_pos: tuple[float, float, float] | None = None,
    rollout_steps: int = 300,
    video_path: str | Path | None = None,
    delaysteps: int | None = None
):
    """Load a trained SAC policy and run a deterministic inference rollout.

    This is the evaluation mode: the model is loaded from disk and then driven through the
    environment for a short fixed number of steps while recording a video. The result is a
    quick sanity check to see whether the policy behaves sensibly after training.
    """
    model_path = Path(model_path)
    if not model_path.is_file():
        raise FileNotFoundError(f"SAC model not found: {model_path}")

    env, _ = make_env(track_file, target_pos=target_pos, delaysteps=delaysteps)
    model = SAC.load(str(model_path), device="auto")
    if video_path is None:
        video_path = model_path.with_suffix(".mp4")

    video_path = save_policy_video(model, env, video_path, n_steps=rollout_steps)
    print(f"Inference rollout video saved to {video_path}")
    return video_path


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Train or run a SAC agent for the MAD car-track environment.")
    parser.add_argument("--track-file", type=str, default=None, help="YAML track definition for the MAD track.")
    parser.add_argument("--target-pos", type=float, nargs=3, default=None, help="Track car to a target position (cx, cey, cepsi).")
    parser.add_argument("--total-timesteps", type=int, default=1_000_000, help="Total training steps for SAC.")
    parser.add_argument("--checkpoint-interval", type=int, default=5_000, help="Frequency (in steps) for model/video checkpoint exports.")
    parser.add_argument("--video-steps", type=int, default=300, help="Number of rollout steps used to produce each checkpoint video.")
    parser.add_argument("--rollout-model", type=str, default=None, help="Saved SAC .zip model to run for inference instead of training.")
    parser.add_argument("--rollout-output", type=str, default=None, help="MP4 path for --rollout-model; defaults beside the model.")
    parser.add_argument("--delaysteps", type=int, default=None, help="Number of delay steps for the car dynamics.")
    args = parser.parse_args()

    if args.rollout_model is not None:
        rollout_sb3_sac(
            model_path=args.rollout_model,
            track_file=args.track_file,
            target_pos=args.target_pos,
            rollout_steps=args.video_steps,
            video_path=args.rollout_output,
            delaysteps=args.delaysteps,
        )
    else:
        train_sb3_sac(
            track_file=args.track_file,
            target_pos=args.target_pos,
            total_timesteps=args.total_timesteps,
            checkpoint_interval=args.checkpoint_interval,
            video_steps=args.video_steps,
            delaysteps=args.delaysteps
        )