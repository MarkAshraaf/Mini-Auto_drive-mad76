#!/usr/bin/env python3

#
# @brief JAX-native (jit/vmap-compatible) car system on track with path following control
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
Pure, jit/vmap-safe counterpart to mbmadcar.carsys_track_ctrlpathfollow.
CarsysTrackCtrlPathFollow, composed from vehicledynamics_jax and
ctrlpathfollow_jax. CarsysTrack/CarsysTrackCtrlPathFollow/VehicleDynamics and
the mujoco-viewer-based Track stay untouched and remain the CPU/interactive
entry points (rendering, YAML loading and the SciPy spline fit are host-only
concerns and are not part of this jit-traced path).

Typical usage::

    import jax
    from mbmadtrack.track import Track
    from mbmadtrack.path_jax import from_scipy_path
    from mbmadcar.carsys_track_ctrlpathfollow_jax import init_state, init_params, step

    track = Track()
    track.load_track("trackparams.yaml")           # host-side: YAML + SciPy spline fit
    path_jax = from_scipy_path(track.center_path)   # host-side, once

    params = init_params()
    state = init_state(x0=[0.0, 0.4, 0.1, 3.14])

    jit_step = jax.jit(lambda state, vref: step(state, vref, path_jax, params))
    state, t = jit_step(state, vref=0.1)

Batched rollout of N cars on the same track with jax.vmap::

    batched_state = jax.tree.map(lambda a: jnp.broadcast_to(a, (N,) + a.shape), state)
    vmapped_step = jax.vmap(lambda state, vref: step(state, vref, path_jax, params),
                             in_axes=(0, 0))
    batched_state, t = vmapped_step(batched_state, vref)
"""

from typing import NamedTuple, Optional, Sequence

import jax.numpy as jnp

import mbmadcar.vehicledynamics_jax as vehicledynamics_jax
import mbmadcar.ctrlpathfollow_jax as ctrlpathfollow_jax
from carparameters import CarParameters as p
from mbmadtrack.path_jax import PathJax, closest_point, eval_spline, from_scipy_path


class CarSysState(NamedTuple):
    vehicle: vehicledynamics_jax.VehicleState
    ctrl: ctrlpathfollow_jax.ControllerState
    center_x: jnp.ndarray
    cxd: jnp.ndarray


class TrackJax(NamedTuple):
    center_path: PathJax
    left_path: PathJax
    right_path: PathJax
    left_points: jnp.ndarray
    right_points: jnp.ndarray


CarSysParams = ctrlpathfollow_jax.ControllerParams  # no extra params needed at this level


def init_params(vmin: float = 0.05) -> CarSysParams:
    return ctrlpathfollow_jax.controller_init_params(vmin=vmin)


def init_state(x0: Optional[Sequence[float]] = None) -> CarSysState:
    """Mirrors CarsysTrackCtrlPathFollow.__init__(track, x0=..., carid=...) (carid only
    matters for rendering colors, which is out of scope here)."""
    return CarSysState(
        vehicle=vehicledynamics_jax.init_state(x0),
        ctrl=ctrlpathfollow_jax.controller_init_state(),
        center_x=jnp.asarray(-1.0, dtype=jnp.float32),
        cxd=jnp.asarray(0.0, dtype=jnp.float32),
    )


def step(state: CarSysState, vref, path_jax: PathJax, params: CarSysParams, periodic: bool = True):
    """
    Mirrors CarsysTrackCtrlPathFollow.step(vref, path).

    :param state: current CarSysState.
    :param vref: reference speed (scalar) [ m/s ].
    :param path_jax: PathJax snapshot of the path used for control (see path_jax.from_scipy_path).
    :param params: CarSysParams built via init_params().
    :param periodic: whether path_jax is a closed-loop track (static, matches Path.periodic).
    :return: (new_state, t) with t the simulation time after the step.
    """
    ctrl_state, un, deltan = ctrlpathfollow_jax.controller_step(
        state.ctrl, state.vehicle.x, vref, path_jax, params, periodic=periodic)
    vehicle_state = vehicledynamics_jax.step(state.vehicle, un, deltan)
    center_x = closest_point(path_jax, vehicle_state.x[1:3], periodic)
    path_length = path_jax.breakpoints[-1]
    cxd = jnp.where(
        state.center_x > -1.0,
        (((center_x - state.center_x + 0.5 * path_length) % path_length) - 0.5 * path_length) / p.dt,
        0.0,
    )
    return CarSysState(vehicle=vehicle_state, ctrl=ctrl_state, center_x=center_x, cxd=cxd), vehicle_state.t


def from_scipy_track(track) -> TrackJax:
    """Build the JAX track snapshot needed by ``get_obs`` and ``get_reward``."""
    return TrackJax(
        center_path=from_scipy_path(track.center_path),
        left_path=from_scipy_path(track.left_path),
        right_path=from_scipy_path(track.right_path),
        left_points=jnp.asarray(track.left_points, dtype=jnp.float32),
        right_points=jnp.asarray(track.right_points, dtype=jnp.float32),
    )


def _contour_error(path_jax: PathJax, vehicle_x, periodic: bool):
    path_x = closest_point(path_jax, vehicle_x[1:3], periodic)
    path_position = eval_spline(path_jax.coeffs, path_jax.breakpoints, path_x, periodic=periodic)
    path_tangent = eval_spline(path_jax.dcoeffs, path_jax.breakpoints, path_x, periodic=periodic)
    path_heading = jnp.arctan2(path_tangent[1], path_tangent[0])
    position_error = vehicle_x[1:3] - path_position
    lateral_error = -jnp.sin(path_heading) * position_error[0] + jnp.cos(path_heading) * position_error[1]
    heading_error = (vehicle_x[3] - path_heading + jnp.pi) % (2.0 * jnp.pi) - jnp.pi
    return path_x, lateral_error, heading_error


def _transform_w2c(points, vehicle_x):
    displacement = points - vehicle_x[1:3]
    cphi = jnp.cos(vehicle_x[3])
    sphi = jnp.sin(vehicle_x[3])
    rotation = jnp.array([[cphi, sphi], [-sphi, cphi]], dtype=jnp.float32)
    return displacement @ rotation.T


def _next_points(points, center_position, num_points: int):
    point_count = points.shape[0] - 1
    closest_index = jnp.argmin(jnp.linalg.norm(points - center_position, axis=1))
    indices = (closest_index + jnp.arange(num_points)) % point_count
    return points[indices]


def get_obs(state: CarSysState, track_jax: TrackJax, periodic: bool = True, num_points: int = 20):
    """Return the single-car observation used by ``CarsysTrack.get_obs``."""
    vehicle_x = state.vehicle.x
    center_x, center_ey, center_epsi = _contour_error(track_jax.center_path, vehicle_x, periodic)
    left_x, left_ey, _ = _contour_error(track_jax.left_path, vehicle_x, periodic)
    right_x, right_ey, _ = _contour_error(track_jax.right_path, vehicle_x, periodic)
    del left_x, right_x
    center_position = eval_spline(
        track_jax.center_path.coeffs,
        track_jax.center_path.breakpoints,
        center_x,
        periodic=periodic,
    )
    left_points = _transform_w2c(_next_points(track_jax.left_points, center_position, num_points), vehicle_x)
    right_points = _transform_w2c(_next_points(track_jax.right_points, center_position, num_points), vehicle_x)
    return jnp.concatenate([
        left_points.reshape(-1),
        right_points.reshape(-1),
        jnp.array([vehicle_x[0] / (p.un_max * p.ku), center_ey, center_epsi / jnp.pi], dtype=jnp.float32),
    ])


def get_reward(state: CarSysState, track_jax: TrackJax, periodic: bool = True):
    """Return the single-car reward used by ``CarsysTrack.get_reward``."""
    vehicle_x = state.vehicle.x
    left_x, left_ey, _ = _contour_error(track_jax.left_path, vehicle_x, periodic)
    right_x, right_ey, _ = _contour_error(track_jax.right_path, vehicle_x, periodic)
    del left_x, right_x
    return jnp.where((right_ey < 0.0) | (left_ey > 0.0), -2.0, state.cxd)


def observe(state: CarSysState, center_path_jax: PathJax, periodic: bool = True):
    """
    Mirrors CarsysTrack.obs (center_x, center_s), used for scoping/rendering only;
    not needed on the hot path if you don't plot/log the centerline projection.

    :param state: current CarSysState.
    :param center_path_jax: PathJax snapshot of the track's centerline.
    :param periodic: whether center_path_jax is a closed-loop track.
    :return: (center_x, center_s) arc length and (x, y) position of the closest centerline point.
    """
    center_x = closest_point(center_path_jax, state.vehicle.x[1:3], periodic)
    center_s = eval_spline(center_path_jax.coeffs, center_path_jax.breakpoints, center_x, periodic=periodic)
    return center_x, center_s
