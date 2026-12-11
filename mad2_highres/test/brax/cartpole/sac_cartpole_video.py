from __future__ import annotations

import argparse
import inspect
import re
from pathlib import Path
from typing import Iterable, Optional

import jax
import numpy as np
from flax.training import checkpoints

import brax.envs as brax_envs
from brax.envs import create as brax_create
from brax.training.agents.sac import train as sac


def _find_checkpoint_steps(ckpt_dir: Path) -> list[int]:
    if not ckpt_dir.exists():
        return []
    steps: set[int] = set()

    # Orbax/Brax style: step directories like 000000005120/
    for p in ckpt_dir.iterdir():
        if p.is_dir() and p.name.isdigit():
            steps.add(int(p.name))

    # Older/flax style: checkpoint_12345
    for p in ckpt_dir.glob("checkpoint_*"):
        m = re.search(r"checkpoint_(\d+)$", p.name)
        if m:
            steps.add(int(m.group(1)))

    return sorted(steps)


def rollout_pipeline_states(env, inference_fn, *, episode_length: int, seed: int) -> list:
    jit_reset = jax.jit(env.reset)
    jit_step = jax.jit(env.step)
    jit_inference = jax.jit(inference_fn)

    rng = jax.random.PRNGKey(seed)
    state = jit_reset(rng)

    rollout = [state.pipeline_state]
    for _ in range(episode_length):
        rng, step_rng = jax.random.split(rng)
        out = jit_inference(state.obs, step_rng)
        action = out[0] if isinstance(out, tuple) else out
        state = jit_step(state, action)
        rollout.append(state.pipeline_state)

    return rollout


def write_video(env, rollout: list, out_path: Path, *, camera: Optional[str] = None) -> Path:
    try:
        import mediapy as media
    except ModuleNotFoundError as e:
        raise ModuleNotFoundError(
            "Missing dependency `mediapy`. Install with: python -m pip install mediapy"
        ) from e

    fps = float(1.0 / env.sys.opt.timestep)

    width, height = max_render_size(env)
    frames = np.asarray(env.render(rollout, width=width, height=height)) if camera else np.asarray(env.render(rollout))
    print(f"Rendering video at {width}x{height} resolution.")

    out_path.parent.mkdir(parents=True, exist_ok=True)
    media.write_video(str(out_path), frames, fps=fps)
    return out_path


def _available_env_names() -> list[str]:
    for attr in ("_envs", "_ENV_DESCS", "ENV_DESCS"):
        d = getattr(brax_envs, attr, None)
        if isinstance(d, dict):
            return sorted(d.keys())
    return []


def max_render_size(env) -> tuple[int, int]:
    mj_model = getattr(env.sys, "mj_model", None)
    if mj_model is not None and hasattr(mj_model, "vis"):
        g = mj_model.vis.global_
        return int(g.offwidth), int(g.offheight)
    return 640, 480  # fallback


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--backend", default="mjx", help="Brax backend, e.g. mjx or generalized")
    ap.add_argument("--timesteps", type=int, default=300_000)
    ap.add_argument("--episode_length", type=int, default=500)
    ap.add_argument("--num_evals", type=int, default=20)
    ap.add_argument("--num_envs", type=int, default=128)
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("--camera", default=None, help="Optional camera name (default: env default)")
    ap.add_argument("--out_dir", default="videos", help="Where to write mp4s")
    ap.add_argument("--ckpt_dir", default="checkpoints_cartpole_sac", help="Checkpoint directory")
    ap.add_argument("--video_every_ckpt", type=int, default=1, help="Write every Nth checkpoint video")
    ap.add_argument("--env", default="inverted_double_pendulum", help="Environment name (varies by Brax version)")
    args = ap.parse_args()

    env_name = args.env
    try:
        env = brax_create(env_name, backend=args.backend)
    except KeyError:
        names = _available_env_names()
        # Try to auto-pick a cartpole-like env name
        cartpole_like = [n for n in names if "cartpole" in n.lower()]
        if cartpole_like:
            env_name = cartpole_like[0]
            print(f'Env "{args.env}" not found; using "{env_name}" instead.')
            env = brax_create(env_name, backend=args.backend)
        else:
            raise KeyError(
                f'Env "{args.env}" not found. Available envs: {names}'
            )

    ckpt_dir = Path(args.ckpt_dir).expanduser().resolve()
    out_dir = Path(args.out_dir).expanduser().resolve()

    def progress(num_steps, metrics):
        # Keep it simple; metrics keys vary by Brax version.
        reward = metrics.get("eval/episode_reward", metrics.get("eval/episode_reward_mean", None))
        print(f"steps={num_steps} eval_reward={reward}")

    # Build kwargs safely across Brax versions
    sig = inspect.signature(sac.train)
    train_kwargs = dict(
        num_timesteps=args.timesteps,
        num_evals=args.num_evals,
        episode_length=args.episode_length,
        normalize_observations=True,
        action_repeat=1,
        num_envs=args.num_envs,
        seed=args.seed,
        progress_fn=progress,
    )
    if "checkpoint_logdir" in sig.parameters:
        train_kwargs["checkpoint_logdir"] = str(ckpt_dir)

    make_inference_fn, params, metrics = sac.train(environment=env, **train_kwargs)

    # Final policy video
    inference_fn = make_inference_fn(params)
    rollout = rollout_pipeline_states(env, inference_fn, episode_length=args.episode_length, seed=args.seed)
    final_path = write_video(env, rollout, out_dir / "final.mp4", camera=args.camera)
    print(f"Wrote: {final_path}")

    # Training-progress videos from checkpoints (if any)
    steps = _find_checkpoint_steps(ckpt_dir)
    if not steps:
        print(f"No checkpoints found in {ckpt_dir} (videos only for final policy).")
        return 0

    for idx, step in enumerate(steps):
        if args.video_every_ckpt > 1 and (idx % args.video_every_ckpt) != 0:
            continue
        restored_params = checkpoints.restore_checkpoint(str(ckpt_dir / f"{step:012d}"), target=params)
        inference_fn = make_inference_fn(restored_params)
        rollout = rollout_pipeline_states(env, inference_fn, episode_length=args.episode_length, seed=args.seed)
        path = write_video(env, rollout, out_dir / f"ckpt_{step}.mp4", camera=args.camera)
        print(f"Wrote: {path}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
