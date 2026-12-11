#!/usr/bin/env python3

#
# @brief Brax version of madsystem_sb3.py: trains the MAD car-on-track policy
#        with Brax SAC, running entirely on GPU.
#
# Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
#
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICUL AR PURPOSE.
# See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

"""
Brax SAC training loop for `CarsysTrackBrax` (carsys_track_brax.py), structured
like `~/src/mad2/test/brax/reedsshepp/sac.py`. Environment reset/step and the
whole SAC training loop are pure JAX and run batched/jitted on GPU (no host
callbacks in the hot loop). MuJoCo is only used at the very end, to render the
final inference rollout to a video, the same way madsystem_sb3.save_policy_video
does: Track.render()/render_line() draw the curbs and
vehicledynamics_jax.VehicleRenderer draws the car, composited with a headless
mujoco.Renderer.
"""

from __future__ import annotations

import argparse
import functools
import pickle
import types
from datetime import datetime
from pathlib import Path

import jax
import mediapy as media
import mujoco
import numpy as np
from brax.training.agents.sac import networks as sac_networks
from brax.training.agents.sac import train as sac
from tensorboardX import SummaryWriter

import mbmadcar.vehicledynamics_jax as vehicledynamics_jax
from carparameters import CarParameters as p
from mbmadcar.carsys_track_brax import CarsysTrackBrax, make_env
from mbmadtrack.track import Track

HIDDEN_LAYER_SIZES = (256, 256, 128)
ACTIVATION = jax.nn.relu
# CarsysTrack truncates episodes at t > 3.0s; CarsysTrackBrax itself never sets `done`
# for this (see carsys_track_brax.py), so this episode_length is what makes brax's
# EpisodeWrapper raise `truncation` (masking the transition) instead of zeroing SAC's
# bootstrap target as if it were a true terminal state.
DEFAULT_EPISODE_LENGTH = round(5.0 / p.dt)


def _require_gpu_backend() -> None:
    """Fail fast instead of silently training on CPU."""
    backend = jax.default_backend()
    if backend != "gpu":
        raise RuntimeError(
            f"jax default backend is '{backend}', expected 'gpu'. "
            "Install jax with CUDA support (`pip install jax[cuda12]`) and ensure a GPU is visible."
        )
    print(f"jax devices: {jax.devices()}")


def _as_float(x):
    try:
        return float(x)
    except Exception:
        return None


def _make_progress_fn(writer: SummaryWriter):
    prev_reward = None

    def progress(num_steps, metrics):
        nonlocal prev_reward
        reward = metrics.get("eval/episode_reward")
        # State.metrics keys from CarsysTrackBrax.step() (e.g. "reward", "progress") are
        # summed per episode and surfaced as "eval/episode_<name>", not "metrics/<name>".
        track_progress = metrics.get("eval/episode_progress")
        u = metrics.get("eval/episode_u")
        # Brax SAC's actual metric keys (all of them get logged to TensorBoard below
        # regardless): episode length is averaged over the eval envs, and losses are
        # under the "training/" prefix, not "eval/episode_length" / "train/critic_loss".
        epslen = metrics.get("eval/avg_episode_length")
        criticloss = metrics.get("training/critic_loss")
        actorloss = metrics.get("training/actor_loss")
        alpha = metrics.get("training/alpha")
        # critic_loss is NOT expected to reach 0 (moving bootstrap target + noisy
        # clipped reward); reward trending up/plateauing is the real convergence signal.
        reward_f = _as_float(reward)
        trend = ""
        if reward_f is not None and prev_reward is not None:
            trend = f" ({'+' if reward_f >= prev_reward else ''}{reward_f - prev_reward:.4f} vs last eval)"
        prev_reward = reward_f if reward_f is not None else prev_reward
        print(
            f"Steps: {num_steps}, Reward: {reward}{trend}, Progress: {track_progress}, "
            f"Episode Length: {epslen}, Critic Loss: {criticloss}, Actor Loss: {actorloss}, Alpha: {alpha}, "
            f"u: {u}"
        )
        step = int(num_steps)
        for k, v in metrics.items():
            fv = _as_float(v)
            if fv is not None:
                writer.add_scalar(k, fv, global_step=step)
        writer.flush()

    return progress


def make_rollout_video(
    env: CarsysTrackBrax,
    track: Track,
    make_inference_fn,
    params,
    *,
    episode_length: int = 300,
    seed: int = 0,
    deterministic: bool = True,
    width: int = 640,
    height: int = 480,
    fps: int = 20,
    out_path: str | Path = "final_rollout.mp4",
) -> Path:
    """Roll out the trained policy on GPU, then render frames with MuJoCo exactly like
    madsystem_sb3.save_policy_video: track.render() (curbs, via Track.render_line()) and
    vehicledynamics_jax.VehicleRenderer.render() (car box + velocity arrow) draw into a
    headless mujoco.Renderer scene for each step of the rollout.
    """
    inference_fn = make_inference_fn(params, deterministic=deterministic)

    jit_reset = jax.jit(env.reset)
    jit_step = jax.jit(env.step)
    jit_inference = jax.jit(inference_fn)

    rng = jax.random.PRNGKey(seed)
    state = jit_reset(rng)

    model_xml = f'<mujoco><visual><global offheight="{height}" offwidth="{width}"/></visual></mujoco>'
    mj_model = mujoco.MjModel.from_xml_string(model_xml)
    mj_data = mujoco.MjData(mj_model)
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

    vehicle_renderer = vehicledynamics_jax.VehicleRenderer(carid=0)

    frames = []
    try:
        for _ in range(episode_length):
            rng, step_rng = jax.random.split(rng)
            out = jit_inference(state.obs, step_rng)
            action = out[0] if isinstance(out, tuple) else out
            state = jit_step(state, action)

            mujoco.mjv_updateScene(mj_model, mj_data, opt, None, cam, mujoco.mjtCatBit.mjCAT_ALL, renderer.scene)
            renderer.scene.ngeom = 0
            track.render(fake_viewer)
            vehicle_renderer.render(state.info["vehicle_x"], fake_viewer)
            frames.append(np.ascontiguousarray(renderer.render()))
    finally:
        renderer.close()

    out_path = Path(out_path)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    media.write_video(str(out_path), np.stack(frames), fps=fps)
    return out_path


def _make_network_factory():
    """Shared SAC network_factory for both training and rollout (must match to load params)."""
    return functools.partial(
        sac_networks.make_sac_networks,
        hidden_layer_sizes=HIDDEN_LAYER_SIZES,
        activation=ACTIVATION,
    )


def train_brax_sac(
    track_file: str | None = None,
    total_steps: int = 10_000_000,
    num_evals: int = 20,
    episode_length: int = DEFAULT_EPISODE_LENGTH,
    num_envs: int = 128,
    save_dir: str | Path = "runs/brax",
    video_steps: int = 300,
    seed: int = 42,
):
    """Train a Brax SAC policy on CarsysTrackBrax (mbmadcar.vehicledynamics_jax dynamics)."""
    _require_gpu_backend()

    env, _track = make_env(track_file)
    save_dir = Path(save_dir)
    save_dir.mkdir(parents=True, exist_ok=True)

    network_factory = _make_network_factory()
    train_fn = functools.partial(
        sac.train,
        num_timesteps=total_steps,
        num_evals=num_evals,
        reward_scaling=1.0,
        episode_length=episode_length,
        normalize_observations=False,
        action_repeat=1,
        num_envs=num_envs,
        batch_size=256,
        min_replay_size=100,
        max_replay_size=200_000,
        grad_updates_per_step=1,
        learning_rate=3e-4,
        discounting=0.99,
        tau=0.005,
        network_factory=network_factory,
        seed=seed,
    )

    logdir = save_dir / f"sac/{datetime.now().strftime('%Y%m%d-%H%M%S')}"
    writer = SummaryWriter(logdir=str(logdir))
    make_inference_fn, params, _metrics = train_fn(environment=env, progress_fn=_make_progress_fn(writer))
    writer.close()

    final_model = save_dir / "sac_policy.pkl"
    with open(final_model, "wb") as f:
        pickle.dump(params, f)
    print(f"Saved Brax SAC policy to {final_model}")

    video_path = save_dir / "final_rollout.mp4"
    eval_env, eval_track = make_env(track_file)
    make_rollout_video(
        eval_env, eval_track, make_inference_fn, params, episode_length=video_steps, out_path=video_path
    )
    print(f"Saved final rollout video to {video_path}")
    return make_inference_fn, params


def rollout_brax_sac(
    model_path: str | Path,
    track_file: str | None = None,
    rollout_steps: int = 300,
    video_path: str | Path | None = None,
):
    """Load a trained Brax SAC policy (pickled params) and run a deterministic inference
    rollout, mirroring madsystem_sb3.rollout_sb3_sac: a quick visual sanity check of the
    policy after training, without re-running train_brax_sac().
    """
    model_path = Path(model_path)
    if not model_path.is_file():
        raise FileNotFoundError(f"Brax SAC policy not found: {model_path}")
    with open(model_path, "rb") as f:
        params = pickle.load(f)

    env, track = make_env(track_file)
    sac_network = _make_network_factory()(
        observation_size=env.observation_size, action_size=env.action_size
    )
    make_inference_fn = sac_networks.make_inference_fn(sac_network)

    if video_path is None:
        video_path = model_path.with_suffix(".mp4")

    video_path = make_rollout_video(
        env, track, make_inference_fn, params, episode_length=rollout_steps, out_path=video_path
    )
    print(f"Inference rollout video saved to {video_path}")
    return video_path


def main():
    parser = argparse.ArgumentParser(description="Train a Brax SAC controller for the MAD car on track (GPU only).")
    parser.add_argument("--track-file", type=str, default=None, help="YAML track definition to load.")
    parser.add_argument("--total-steps", type=int, default=10_000_000, help="Number of SAC training timesteps.")
    parser.add_argument("--num-evals", type=int, default=50, help="Number of evaluations during training.")
    parser.add_argument("--episode-length", type=int, default=DEFAULT_EPISODE_LENGTH, help="Episode length in environment steps.")
    parser.add_argument("--num-envs", type=int, default=128, help="Number of parallel envs for SAC.")
    parser.add_argument("--save-dir", type=str, default="runs/brax", help="Directory for checkpoints and rollout output.")
    parser.add_argument("--video-steps", type=int, default=300, help="Number of steps in the final rollout video.")
    parser.add_argument("--seed", type=int, default=42, help="Random seed.")
    args = parser.parse_args()
    train_brax_sac(
        track_file=args.track_file,
        total_steps=args.total_steps,
        num_evals=args.num_evals,
        episode_length=args.episode_length,
        num_envs=args.num_envs,
        save_dir=args.save_dir,
        video_steps=args.video_steps,
        seed=args.seed,
    )


if __name__ == "__main__":
    main()
