#!/usr/bin/env python3

#
# @brief Brax version of CarsysTrack (car system on track), for GPU-resident SAC training.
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
Brax `PipelineEnv` counterpart of `mbmadcar.carsys_track.CarsysTrack`, structured
like `~/src/mad2/test/brax/reedsshepp/reedsshepp.py`. Dynamics come from the
jit/vmap-safe bicycle model in `mbmadcar.vehicledynamics_jax` and reward/
observation come from the jit/vmap-safe track contour-error math in
`mbmadtrack.path_jax`, so reset()/step() are pure JAX and run entirely on GPU
under `brax.training.agents.sac.train` (batched envs + jit + vmap, no host
callbacks). An MJCF free-joint chassis (`car_track.xml`) is loaded purely to
supply `pipeline_state.q`/`qd` for MuJoCo-based rendering of the final rollout
video; it plays no role in the dynamics or the training loop itself.
"""

from __future__ import annotations

from pathlib import Path
from typing import NamedTuple, Optional, Sequence

import jax
import jax.numpy as jnp
from brax.envs.base import PipelineEnv, State
from brax.io import mjcf

from carparameters import CarParameters as p
from mbmadcar.vehicledynamics_jax import VehicleState, init_state as init_vehicle_state, step as step_vehicle_state
from mbmadtrack.path_jax import PathJax, closest_point, eval_spline, from_scipy_path
from mbmadtrack.track import Track

_CAR_XML = Path(__file__).with_name("car_track.xml")
_NUM_BOUNDARY_POINTS = 20  # left/right curb points included in the observation, mirrors CarsysTrack


class TrackJax(NamedTuple):
    center_path: PathJax
    left_path: PathJax
    right_path: PathJax
    left_points: jnp.ndarray
    right_points: jnp.ndarray


def from_scipy_track(track: Track) -> TrackJax:
    """Build the jit/vmap-safe track snapshot needed by reset()/step() (host-side, once)."""
    return TrackJax(
        center_path=from_scipy_path(track.center_path),
        left_path=from_scipy_path(track.left_path),
        right_path=from_scipy_path(track.right_path),
        left_points=jnp.asarray(track.left_points, dtype=jnp.float32),
        right_points=jnp.asarray(track.right_points, dtype=jnp.float32),
    )


def _contour_error(path_jax: PathJax, vehicle_x, periodic: bool = True):
    path_x = closest_point(path_jax, vehicle_x[1:3], periodic)
    position = eval_spline(path_jax.coeffs, path_jax.breakpoints, path_x, periodic=periodic)
    tangent = eval_spline(path_jax.dcoeffs, path_jax.breakpoints, path_x, periodic=periodic)
    heading = jnp.arctan2(tangent[1], tangent[0])
    d = vehicle_x[1:3] - position
    ey = -jnp.sin(heading) * d[0] + jnp.cos(heading) * d[1]
    epsi = (vehicle_x[3] - heading + jnp.pi) % (2.0 * jnp.pi) - jnp.pi
    return path_x, position, ey, epsi


def _transform_w2c(points, vehicle_x):
    d = points - vehicle_x[1:3]
    cphi = jnp.cos(vehicle_x[3])
    sphi = jnp.sin(vehicle_x[3])
    rot_w2c = jnp.array([[cphi, sphi], [-sphi, cphi]], dtype=jnp.float32)
    return d @ rot_w2c.T


def _next_points(points, center_position, num_points: int):
    """Fixed-size, jit-friendly stand-in for Track.get_next_points (wrap-around gather)."""
    point_count = points.shape[0] - 1
    closest_index = jnp.argmin(jnp.linalg.norm(points - center_position, axis=1))
    indices = (closest_index + jnp.arange(num_points)) % point_count
    return points[indices]


def _quat_from_yaw(psi):
    half = 0.5 * psi
    return jnp.stack([jnp.cos(half), jnp.zeros_like(psi), jnp.zeros_like(psi), jnp.sin(half)])


class CarsysTrackBrax(PipelineEnv):
    """Brax car-on-track environment driving mbmadcar's bicycle model with SAC.

    Observation/action/reward mirror `CarsysTrack`: obs = [left curb points (car
    frame), right curb points (car frame), v/(un_max*ku), center_ey,
    center_epsi/pi] (83-dim with the default 20 boundary points per side).
    Actions are in [-1, 1]^2 (as produced by the tanh-squashed SAC policy) and
    are scaled by `p.sac_tanh_factor * [un_max, deltan_max]`, exactly like
    CarsysTrack's `action_space` bounds; `VehicleDynamics`/`step_vehicle_state`
    then clips to the real [un_min, un_max] x [deltan_min, deltan_max] range.
    Like CarsysTrack, the episode never terminates early on off-track driving
    (only accrues the off-track penalty reward); `done` reflects only the
    same t > 3.0 truncation as `CarsysTrack.step`.
    """

    @property
    def action_size(self) -> int:
        return 2

    def __init__(self, track: Track, x0: Optional[Sequence[float]] = None, num_boundary_points: int = _NUM_BOUNDARY_POINTS, **kwargs):
        sys = mjcf.load(str(_CAR_XML))
        # "positional" is Brax's own pure-JAX rigid-body pipeline; dynamics/reward here
        # are computed entirely by vehicledynamics_jax, so pipeline_init/replace only
        # need to carry q/qd for MuJoCo-based rendering, not simulate real physics.
        super().__init__(sys=sys, backend="positional", **kwargs)
        self._track = from_scipy_track(track)
        self._x0 = None if x0 is None else jnp.asarray(x0, dtype=jnp.float32)
        self._num_boundary_points = num_boundary_points

    def reset(self, rng: jnp.ndarray) -> State:
        if self._x0 is not None:
            vehicle_x = self._x0
        else:
            s1_key, s2_key, psi_key, v_key = jax.random.split(rng, 4)
            s1 = jax.random.uniform(s1_key, (), minval=-0.1, maxval=0.9)
            s2 = jax.random.uniform(s2_key, (), minval=-0.05, maxval=0.45)
            psi = jax.random.uniform(psi_key, (), minval=-jnp.pi, maxval=jnp.pi)
            v = jax.random.uniform(v_key, (), minval=0.0, maxval=p.ku * p.un_max)
            vehicle_x = jnp.array([v, s1, s2, psi], dtype=jnp.float32)

        vehicle_state = init_vehicle_state(vehicle_x)
        pipeline_state = self.pipeline_init(*self._pipeline_qqd(vehicle_state.x))

        obs = self._get_obs(vehicle_state.x)
        # CarsysTrack.reset() calls _update_obs() once, which caches the real cx at the
        # reset pose (not a -1 sentinel); otherwise the first step() of every episode
        # would spuriously force cxd/reward to 0 instead of the real progress reward.
        center_x0, _, _, _ = _contour_error(self._track.center_path, vehicle_state.x)
        reward = jnp.asarray(0.0, dtype=jnp.float32)
        done = jnp.asarray(0.0, dtype=jnp.float32)
        metrics = {
            "reward": reward,
            "progress": jnp.float32(0.0),            
        }
        info = {
            "vehicle_x": vehicle_state.x,
            "u": vehicle_state.u_fifo,
            "t": vehicle_state.t,
            "center_x": center_x0,
        }
        return State(pipeline_state, obs, reward, done, metrics, info)

    def step(self, state: State, action: jnp.ndarray) -> State:
        # Mirrors CarsysTrack's action_space bounds ([-1, 1] scaled by
        # p.sac_tanh_factor); step_vehicle_state() itself clips to the real
        # un/deltan range, exactly like VehicleDynamics.step().
        action = jnp.clip(jnp.asarray(action, dtype=jnp.float32), -1.0, 1.0)
        un = action[0] * p.un_max * p.sac_tanh_factor
        deltan = action[1] * p.deltan_max * p.sac_tanh_factor

        vehicle_state = VehicleState(
            x=state.info["vehicle_x"], u_fifo=state.info["u"], t=state.info["t"]
        )
        vehicle_state = step_vehicle_state(vehicle_state, un, deltan)

        center_xkm1 = state.info["center_x"]
        center_x, _center_position, center_ey, center_epsi = _contour_error(self._track.center_path, vehicle_state.x)
        path_length = self._track.center_path.breakpoints[-1]
        cxd = jnp.where(
            center_xkm1 > -1.0,
            (((center_x - center_xkm1 + 0.5 * path_length) % path_length) - 0.5 * path_length) / p.dt,
            0.0,
        )
        _, _, left_ey, _ = _contour_error(self._track.left_path, vehicle_state.x)
        _, _, right_ey, _ = _contour_error(self._track.right_path, vehicle_state.x)

        hard_offtrack = (right_ey < -p.reward_offtrack_ey_hard) | (left_ey > p.reward_offtrack_ey_hard)
        soft_offtrack = (right_ey < -p.reward_offtrack_ey_soft) | (left_ey > p.reward_offtrack_ey_soft)
        speed_offtrack = jnp.abs(cxd) > p.reward_cxd_max

        # Mirrors the if/elif/elif/else priority of CarsysTrack._update_obs's reward.
        reward = jnp.clip(cxd / p.reward_cxd_max, -1.0, 1.0)
        reward = jnp.where(speed_offtrack, p.reward_offtrack_hard, reward)
        reward = jnp.where(soft_offtrack, p.reward_offtrack_soft, reward)
        reward = jnp.where(hard_offtrack, p.reward_offtrack_hard, reward)
        reward = jnp.asarray(reward, dtype=jnp.float32)

        pipeline_q, pipeline_qd = self._pipeline_qqd(vehicle_state.x)
        pipeline_state = state.pipeline_state.replace(q=pipeline_q, qd=pipeline_qd)
        obs = self._get_obs(vehicle_state.x)
        # CarsysTrack.step: terminated=False always (truncated=t>3.0 is a *time-limit*,
        # not a real terminal state, so it must NOT zero SAC's bootstrap target). Brax's
        # SAC critic loss only bootstraps correctly through time limits (masking the
        # transition instead of zeroing its value) when the wrapper's own episode_length
        # step counter raises `truncation`, not when the env itself sets `done`; so this
        # env never sets done, and train_brax_sac() sets episode_length = round(3.0/dt).
        done = jnp.asarray(0.0, dtype=jnp.float32)

        metrics = {
            "reward": reward,
            "progress": cxd,
        }
        # Merge (not replace) so wrapper-injected keys (first_pipeline_state,
        # first_obs, truncation, steps, ...) survive across scan iterations.
        info = dict(state.info)
        info.update(
            vehicle_x=vehicle_state.x,
            u=vehicle_state.u_fifo,
            t=vehicle_state.t,
            center_x=center_x,
        )
        return state.replace(
            pipeline_state=pipeline_state, obs=obs, reward=reward, done=done, metrics=metrics, info=info
        )

    def _get_obs(self, vehicle_x) -> jnp.ndarray:
        _, center_position, center_ey, center_epsi = _contour_error(self._track.center_path, vehicle_x)
        left_points = _transform_w2c(
            _next_points(self._track.left_points, center_position, self._num_boundary_points), vehicle_x
        )
        right_points = _transform_w2c(
            _next_points(self._track.right_points, center_position, self._num_boundary_points), vehicle_x
        )
        return jnp.clip(jnp.concatenate([
            left_points.reshape(-1),
            right_points.reshape(-1),
            jnp.array([vehicle_x[0] / (p.un_max * p.ku), center_ey, center_epsi / jnp.pi], dtype=jnp.float32),
        ]), -1.0, 1.0)

    @staticmethod
    def _pipeline_qqd(vehicle_x):
        """Project [v, s1, s2, psi] onto the free-joint q/qd used only for rendering."""
        quat = _quat_from_yaw(vehicle_x[3])
        q = jnp.array(
            [vehicle_x[1], vehicle_x[2], 0.02, quat[0], quat[1], quat[2], quat[3]], dtype=jnp.float32
        )
        vx = vehicle_x[0] * jnp.cos(vehicle_x[3])
        vy = vehicle_x[0] * jnp.sin(vehicle_x[3])
        qd = jnp.array([vx, vy, 0.0, 0.0, 0.0, 0.0], dtype=jnp.float32)
        return q, qd


def make_env(track_file: Optional[str] = None, x0: Optional[Sequence[float]] = None) -> tuple[CarsysTrackBrax, Track]:
    if track_file is None:
        track_file = "~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml"
    track = Track()
    track.load_track(track_file)
    return CarsysTrackBrax(track, x0=x0), track
