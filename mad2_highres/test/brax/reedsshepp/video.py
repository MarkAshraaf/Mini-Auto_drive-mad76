from __future__ import annotations

from pathlib import Path

import jax
import numpy as np


def make_rollout_video(
    env,
    make_inference_fn,
    params,
    *,
    episode_length: int = 200,
    seed: int = 0,
    deterministic: bool = False,
    override_action0: float | None = None,
    camera: str | None = None,
    width: int | None = None,
    height: int | None = None,
    out_path: str | Path = "inference.mp4",
) -> Path:
    try:
        import mediapy as media
    except ModuleNotFoundError as e:
        raise ModuleNotFoundError(
            "Missing dependency `mediapy`. Install with: python -m pip install mediapy"
        ) from e

    inference_fn = make_inference_fn(params, deterministic=deterministic)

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
        if override_action0 is not None:
            action = action.at[0].set(float(override_action0))
        state = jit_step(state, action)
        rollout.append(state.pipeline_state)

    render_kwargs = {}
    if camera is not None:
        render_kwargs["camera"] = camera
    if width is not None:
        render_kwargs["width"] = int(width)
    if height is not None:
        render_kwargs["height"] = int(height)

    try:
        frames = np.asarray(env.render(rollout, **render_kwargs))
    except TypeError:
        # Some env.render implementations don't accept width/height/camera kwargs.
        frames = np.asarray(env.render(rollout))
    except ValueError as e:
        # fallback if the named camera doesn't exist
        if camera and "camera" in str(e) and "does not exist" in str(e):
            frames = np.asarray(env.render(rollout))
        else:
            raise
    fps = float(1.0 / env.sys.opt.timestep)

    out_path = Path(out_path)
    media.write_video(str(out_path), frames, fps=fps)
    return out_path


if __name__ == "__main__":
    raise SystemExit("Import `make_rollout_video` and call it after training (see `sac.py`).")