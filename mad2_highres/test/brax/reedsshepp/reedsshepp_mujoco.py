from __future__ import annotations

from dataclasses import dataclass
from pathlib import Path
from typing import Any

import numpy as np

import jax.numpy as jnp

from reeds_shepp_kinematics import ReedsSheppKinematics


@dataclass
class MujocoStepResult:
    obs: np.ndarray
    reward: float
    done: bool
    info: dict[str, Any]


def load_track_polylines(trackparams_path: str | Path) -> list[np.ndarray]:
    """Loads left/right curb polylines from trackparams.yaml.

    Expected keys under `/mad/track -> ros__parameters` are:
    - `sl1`, `sl2`: left curb x/y waypoints
    - `sr1`, `sr2`: right curb x/y waypoints
    """

    try:
        import yaml
    except ModuleNotFoundError as e:
        raise ModuleNotFoundError(
            "Missing dependency `PyYAML`. Install with: python -m pip install PyYAML"
        ) from e

    with Path(trackparams_path).open("r", encoding="utf-8") as stream:
        raw = yaml.safe_load(stream)

    params = raw.get("/mad/track", {}).get("ros__parameters", {})
    required_keys = (("sl1", "sl2"), ("sr1", "sr2"))
    polylines: list[np.ndarray] = []

    for x_key, y_key in required_keys:
        if x_key not in params or y_key not in params:
            raise KeyError(f"Missing `{x_key}`/`{y_key}` in {trackparams_path}")

        xs = np.asarray(params[x_key], dtype=np.float64)
        ys = np.asarray(params[y_key], dtype=np.float64)
        if xs.shape != ys.shape:
            raise ValueError(
                f"Waypoint arrays `{x_key}` and `{y_key}` must have matching lengths."
            )

        zs = np.full(xs.shape, 0.01, dtype=np.float64)
        polylines.append(np.column_stack((xs, ys, zs)))

    return polylines


class ReedsSheppCarMuJoCo:
    """Plain-MuJoCo wrapper that shares the same kinematic model as the Brax env.

    This is meant for debugging and visualization with MuJoCo tooling while keeping
    the exact same action/state update logic as `ReedsSheppCar`.

    Requires `mujoco` (the official Python bindings).
    """

    def __init__(
        self,
        xml_path: str | Path = "car.xml",
        *,
        wheelbase: float = 0.2,
        v_min: float = float("-inf"),
        v_max: float = float("inf"),
        phi_max: float = float("inf"),
        track_polylines: list[np.ndarray] | None = None,
        track_line_radius: float = 0.01,
    ):
        try:
            import mujoco
        except ModuleNotFoundError as e:
            raise ModuleNotFoundError(
                "Missing dependency `mujoco`. Install with: python -m pip install mujoco"
            ) from e

        self._mujoco = mujoco
        self.model = mujoco.MjModel.from_xml_path(str(xml_path))
        self.data = mujoco.MjData(self.model)

        self.dt = float(self.model.opt.timestep)
        self.wheelbase = float(wheelbase)
        self._kin = ReedsSheppKinematics()
        self.v_min = float(v_min)
        self.v_max = float(v_max)
        self.phi_max = float(phi_max)
        self.track_polylines = [np.asarray(polyline, dtype=np.float64) for polyline in (track_polylines or [])]
        self.track_line_radius = float(track_line_radius)
        self.track_line_rgba = (
            np.asarray([0.95, 0.3, 0.2, 1.0], dtype=np.float32),
            np.asarray([0.15, 0.45, 0.95, 1.0], dtype=np.float32),
        )

        # Cache indices for the free joint qpos/qvel.
        # For a single free joint, qpos[:7] and qvel[:6] correspond to it.
        if self.model.nq < 7 or self.model.nv < 6:
            raise ValueError("Model must have a free joint (nq>=7, nv>=6).")

        self.reset()

    def reset(self, *, x: float = 0.0, y: float = 0.0, theta: float = 0.0) -> np.ndarray:
        mujoco = self._mujoco

        self.data.qpos[:] = 0.0
        self.data.qvel[:] = 0.0

        # qpos: [x,y,z,qw,qx,qy,qz]
        self.data.qpos[0] = x
        self.data.qpos[1] = y
        self.data.qpos[2] = 0.1  # keep above plane like the MJCF default

        q = self._kin.quat_from_yaw(jnp.asarray(theta, dtype=jnp.float32))
        self.data.qpos[3] = float(q[0])
        self.data.qpos[4] = float(q[1])
        self.data.qpos[5] = float(q[2])
        self.data.qpos[6] = float(q[3])

        mujoco.mj_forward(self.model, self.data)
        return self._get_obs()

    def step(self, action: np.ndarray) -> MujocoStepResult:
        v_cmd = float(action[0])
        phi = float(action[1])

        # Apply optional action limits (defaults are +/-inf).
        if v_cmd < self.v_min:
            v_cmd = self.v_min
        elif v_cmd > self.v_max:
            v_cmd = self.v_max
        if phi < -self.phi_max:
            phi = -self.phi_max
        elif phi > self.phi_max:
            phi = self.phi_max

        # Extract yaw from quaternion
        theta = self._kin.yaw_from_quat_xyzw(
            jnp.asarray(self.data.qpos[3], dtype=jnp.float32),
            jnp.asarray(self.data.qpos[4], dtype=jnp.float32),
            jnp.asarray(self.data.qpos[5], dtype=jnp.float32),
            jnp.asarray(self.data.qpos[6], dtype=jnp.float32),
        )

        new_x, new_y, new_theta, vx, vy, wz = self._kin.kinematic_bicycle_step(
            x=jnp.asarray(self.data.qpos[0], dtype=jnp.float32),
            y=jnp.asarray(self.data.qpos[1], dtype=jnp.float32),
            theta=theta,
            v_cmd=jnp.asarray(v_cmd, dtype=jnp.float32),
            phi=jnp.asarray(phi, dtype=jnp.float32),
            dt=jnp.asarray(self.dt, dtype=jnp.float32),
            wheelbase=jnp.asarray(self.wheelbase, dtype=jnp.float32),
        )

        self.data.qpos[0] = float(new_x)
        self.data.qpos[1] = float(new_y)

        q = self._kin.quat_from_yaw(new_theta)
        self.data.qpos[3] = float(q[0])
        self.data.qpos[4] = float(q[1])
        self.data.qpos[5] = float(q[2])
        self.data.qpos[6] = float(q[3])

        # qvel: [vx,vy,vz, wx,wy,wz]
        self.data.qvel[0] = float(vx)
        self.data.qvel[1] = float(vy)
        self.data.qvel[2] = 0.0
        self.data.qvel[3] = 0.0
        self.data.qvel[4] = 0.0
        self.data.qvel[5] = float(wz)

        self._mujoco.mj_forward(self.model, self.data)

        x = float(self.data.qpos[0])
        y = float(self.data.qpos[1])
        reward = -((abs(x - 10.0) + abs(y - 0.0)))

        obs = self._get_obs()
        done = False
        info = {"x": x, "y": y, "theta": float(new_theta)}
        return MujocoStepResult(obs=obs, reward=reward, done=done, info=info)

    def _get_obs(self) -> np.ndarray:
        return np.concatenate([np.asarray(self.data.qpos, dtype=np.float32), np.asarray(self.data.qvel, dtype=np.float32)])

    def update_renderer_scene(self, renderer, *, camera: str | None = None) -> None:
        renderer.update_scene(self.data, camera=camera)
        self._add_track_polylines_to_scene(renderer.scene)

    def _add_track_polylines_to_scene(self, scene) -> None:
        if not self.track_polylines:
            return

        mujoco = self._mujoco
        default_size = np.zeros(3, dtype=np.float64)
        default_pos = np.zeros(3, dtype=np.float64)
        default_mat = np.eye(3, dtype=np.float64).reshape(-1)

        for polyline_index, polyline in enumerate(self.track_polylines):
            rgba = self.track_line_rgba[polyline_index % len(self.track_line_rgba)]
            for start, end in zip(polyline[:-1], polyline[1:]):
                if scene.ngeom >= scene.maxgeom:
                    raise RuntimeError(
                        "MuJoCo scene ran out of geom slots while drawing track polylines."
                    )

                geom = scene.geoms[scene.ngeom]
                mujoco.mjv_initGeom(
                    geom,
                    mujoco.mjtGeom.mjGEOM_CAPSULE,
                    default_size,
                    default_pos,
                    default_mat,
                    rgba,
                )
                mujoco.mjv_connector(
                    geom,
                    mujoco.mjtGeom.mjGEOM_CAPSULE,
                    self.track_line_radius,
                    np.asarray(start, dtype=np.float64),
                    np.asarray(end, dtype=np.float64),
                )
                scene.ngeom += 1

    def render_rgb(self, *, width: int = 640, height: int = 480, camera: str | None = None) -> np.ndarray:
        """Renders a single frame using MuJoCo's offscreen renderer."""
        renderer = self._mujoco.Renderer(self.model, height=height, width=width)
        self.update_renderer_scene(renderer, camera=camera)
        return renderer.render()
