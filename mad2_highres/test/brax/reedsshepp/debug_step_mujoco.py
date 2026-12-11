import argparse
import time

import numpy as np

from reedsshepp_mujoco import ReedsSheppCarMuJoCo, load_track_polylines


def _make_live_renderer(env: ReedsSheppCarMuJoCo, *, width: int, height: int, camera: str | None):
    """Creates a simple live viewer using matplotlib + mujoco.Renderer."""
    try:
        import mujoco
    except ModuleNotFoundError as e:
        raise ModuleNotFoundError(
            "Missing dependency `mujoco`. Install with: python -m pip install mujoco"
        ) from e

    try:
        import matplotlib.pyplot as plt
    except ModuleNotFoundError as e:
        raise ModuleNotFoundError(
            "Missing dependency `matplotlib`. Install with: python -m pip install matplotlib"
        ) from e

    renderer = mujoco.Renderer(env.model, height=height, width=width)

    plt.ion()
    fig, ax = plt.subplots(num="ReedsSheppCarMuJoCo")
    ax.axis("off")

    env.update_renderer_scene(renderer, camera=camera)
    frame = renderer.render()
    im = ax.imshow(frame)
    fig.canvas.draw_idle()
    fig.canvas.flush_events()

    def render_step():
        env.update_renderer_scene(renderer, camera=camera)
        im.set_data(renderer.render())
        fig.canvas.draw_idle()
        fig.canvas.flush_events()

    return render_step


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--steps", type=int, default=100)
    parser.add_argument("--xml", type=str, default="car.xml")
    parser.add_argument("--v", type=float, default=1.0)
    parser.add_argument("--phi", type=float, default=0.2)
    parser.add_argument("--render", action="store_true", help="live render each step (offscreen RGB)")
    parser.add_argument("--camera", type=str, default="top")
    parser.add_argument("--width", type=int, default=640)
    parser.add_argument("--height", type=int, default=480)
    parser.add_argument(
        "--trackparams",
        type=str,
        default=None,
        help="YAML file with curb waypoints (expects sl1/sl2 and sr1/sr2).",
    )
    parser.add_argument(
        "--realtime",
        action="store_true",
        help="sleep ~dt between steps (closer to realtime; rendering speed may still dominate)",
    )
    args = parser.parse_args()

    track_polylines = load_track_polylines(args.trackparams) if args.trackparams else None
    env = ReedsSheppCarMuJoCo(args.xml, track_polylines=track_polylines)

    obs = env.reset(x=0.0, y=0.0, theta=0.0)
    print("obs_shape:", obs.shape)
    print("dt:", env.dt)

    a = np.array([args.v, args.phi], dtype=np.float32)

    render_step = None
    if args.render:
        render_step = _make_live_renderer(env, width=args.width, height=args.height, camera=args.camera)
        render_step()

    for t in range(args.steps):
        res = env.step(a)
        x = res.info["x"]
        y = res.info["y"]
        theta = res.info["theta"]
        print(f"t={t} x,y,theta:", float(x), float(y), float(theta))

        if render_step is not None:
            render_step()

        if args.realtime:
            time.sleep(env.dt)


if __name__ == "__main__":
    main()
