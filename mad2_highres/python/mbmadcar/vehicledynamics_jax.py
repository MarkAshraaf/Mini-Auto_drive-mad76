#!/usr/bin/env python3

#
# @brief JAX-native (jit/vmap-compatible) vehicle dynamics model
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
Pure, jit/vmap-safe counterpart to mbmadcar.vehicledynamics.VehicleDynamics.

Same bicycle-model equations and the same CarParameters as VehicleDynamics, but
with all state carried explicitly (VehicleState in, VehicleState out) instead of
mutated on self, and with Python-level branching replaced by jnp.clip/jnp.where
so the model can be traced by jax.jit, batched with jax.vmap, and rolled out
with jax.lax.scan. VehicleDynamics itself is untouched and remains the CPU/
interactive-viewer entry point (it also owns rendering, which stays host-side).
"""

from typing import NamedTuple, Optional, Sequence

import jax
import jax.numpy as jnp
import mujoco
import numpy as np
from carparameters import CarParameters as p

DELAYSTEPS = 0 #int(round(p.Tt / p.dt))       # number of control-sample steps of action delay
MINORSTEPS = int(round(p.dt / p.dtsim))    # number of RK4 substeps per control-sample step


class VehicleState(NamedTuple):
    x: jnp.ndarray       # [v, s1, s2, psi]
    u_fifo: jnp.ndarray  # (max(DELAYSTEPS, 1), 2) delayed [un, deltan] queue
    t: jnp.ndarray       # scalar simulation time


def init_state(x0: Optional[Sequence[float]] = None) -> VehicleState:
    """Build the initial VehicleState, mirroring VehicleDynamics.__init__(x0=...)."""
    if x0 is None:
        x0 = [0.0, 0.0, 0.0, 0.0]
    return VehicleState(
        x=jnp.asarray(x0, dtype=jnp.float32),
        u_fifo=jnp.zeros((max(DELAYSTEPS, 1), 2), dtype=jnp.float32),
        t=jnp.asarray(0.0, dtype=jnp.float32),
    )


def _ode(x, u):
    d0 = p.kd0 + p.kd1 * jnp.abs(u[0] * u[1])
    d = jnp.clip(u[0], -d0, d0)
    delta = u[1] * p.delta_max / p.deltan_max
    return jnp.array([
        (-x[0] + p.ku * (u[0] - d)) / p.T,
        x[0] * jnp.cos(x[3]),
        x[0] * jnp.sin(x[3]),
        x[0] / (p.l + p.EG * jnp.sign(x[0]) * x[0] ** 2) * jnp.tan(delta),
    ], dtype=jnp.float32)


def _rk4(x, u, dt):
    k1 = _ode(x, u)
    k2 = _ode(x + 0.5 * dt * k1, u)
    k3 = _ode(x + 0.5 * dt * k2, u)
    k4 = _ode(x + dt * k3, u)
    return x + dt * (k1 + 2.0 * k2 + 2.0 * k3 + k4) / 6.0


def step(state: VehicleState, un, deltan) -> VehicleState:
    """
    Advance one control-sample step (p.dt), mirroring VehicleDynamics.step().

    :param state: current VehicleState.
    :param un: normalized motor signal [ 1 ] (scalar, will be clipped).
    :param deltan: normalized steering signal [ 1 ] (scalar, will be clipped).
    :return: new VehicleState after p.dt of simulated time.
    """
    un = jnp.clip(un, p.un_min, p.un_max)
    deltan = jnp.clip(deltan, p.deltan_min, p.deltan_max)

    if DELAYSTEPS > 0:
        u = state.u_fifo[0, :]
        u_fifo = jnp.roll(state.u_fifo, -1, axis=0).at[-1, :].set(jnp.array([un, deltan]))
    else:
        u = jnp.array([un, deltan])
        u_fifo = state.u_fifo

    x = jax.lax.fori_loop(0, MINORSTEPS, lambda i, x: _rk4(x, u, p.dtsim), state.x)

    return VehicleState(x=x, u_fifo=u_fifo, t=state.t + p.dt)


class VehicleRenderer:
    """Host-side rendering helper, porting VehicleDynamics.render() (the car box +
    velocity arrow scene geoms; VehicleDynamics.render() has no scope/plotting code to
    port) to draw a plain VehicleState.x array instead of an instance's self.x. step()/
    init_state() above stay jit/vmap-safe; this class is only ever used host-side, e.g.
    for exporting rollout videos.
    """

    def __init__(self, carid: int = 0):
        self.carid = carid
        self._geom_id = None
        self._vel_geom_id = None

    def reset(self):
        self._geom_id = None
        self._vel_geom_id = None

    def render(self, x, viewer=None):
        """
        Render the vehicle in the given viewer.

        :param x: vehicle state array [v, s1, s2, psi] (e.g. VehicleState.x).
        :param viewer: An already-open mujoco passive viewer (or scene-like stand-in) to draw into.
        """
        if viewer is None:
            return

        x = np.asarray(x, dtype=np.float64)
        size = np.asarray(p.boxsize, dtype=np.float64).reshape(-1)
        if size.size != 3:
            raise ValueError("p.boxsize must contain [length, width, height]")

        half_size = size / 2.0
        psi = float(x[3])
        c, s = np.cos(psi), np.sin(psi)
        rotation = np.array(
            [[c, -s, 0.0], [s, c, 0.0], [0.0, 0.0, 1.0]],
            dtype=np.float32,
        )
        base_position = np.array([x[1], x[2], 0.0], dtype=np.float32)
        position = base_position + rotation @ np.array([p.lr, 0.0, half_size[2]], dtype=np.float32)

        init_box = self._geom_id is None
        if init_box:
            self._geom_id = viewer.user_scn.ngeom
        viewer.user_scn.ngeom = max(viewer.user_scn.ngeom, self._geom_id + 1)

        geom = viewer.user_scn.geoms[self._geom_id]
        if init_box or geom.type != mujoco.mjtGeom.mjGEOM_BOX:
            mujoco.mjv_initGeom(
                geom,
                mujoco.mjtGeom.mjGEOM_BOX,
                half_size,
                position,
                rotation.flatten(),
                np.array(p.boxcolors[self.carid], dtype=np.float32),
            )
            geom.emission = 1.0  # self-illuminate: scene has no lights
        else:
            geom.pos[:] = position
            geom.mat[:] = rotation

        # Velocity vector: starts at the car's position, points along heading x[3],
        # length proportional to speed x[0].
        vel_scale = 1.0  # arrow length per unit speed [ s ]
        start = np.array([x[1], x[2], p.boxsize[2]], dtype=np.float64)
        end = start + float(x[0]) * vel_scale * np.array([np.cos(psi), np.sin(psi), 0.0], dtype=np.float64)

        init_vel = self._vel_geom_id is None
        if init_vel:
            self._vel_geom_id = viewer.user_scn.ngeom
        viewer.user_scn.ngeom = max(viewer.user_scn.ngeom, self._vel_geom_id + 1)

        vel_geom = viewer.user_scn.geoms[self._vel_geom_id]
        if init_vel or vel_geom.type != mujoco.mjtGeom.mjGEOM_ARROW:
            mujoco.mjv_initGeom(
                vel_geom,
                mujoco.mjtGeom.mjGEOM_ARROW,
                np.zeros(3),
                np.zeros(3),
                np.eye(3).flatten(),
                np.array([1.0, 1.0, 0.0, 1.0], dtype=np.float32),
            )
            vel_geom.emission = 1.0  # self-illuminate: scene has no lights
        mujoco.mjv_connector(
            vel_geom,
            mujoco.mjtGeom.mjGEOM_ARROW,
            0.003,
            start,
            end,
        )
