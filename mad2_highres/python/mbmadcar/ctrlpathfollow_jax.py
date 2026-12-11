#!/usr/bin/env python3

#
# @brief JAX-native (jit/vmap-compatible) path following controller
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
Pure, jit/vmap-safe counterpart to mbmadcar.ctrlpathfollow (Pid, SmithPredictor,
PathFollowingController, Controller). mbctrl.pid.Pid and mbctrl.smithpredictor.
SmithPredictor are untouched and remain the CPU/interactive entry points; each
class here has a matching *State (mutable data, carried explicitly) and *Params
(fixed hyperparameters, safe to treat as jit constants) NamedTuple plus a pure
`*_step(state, input, params) -> (new_state, output)` function, so they compose
with jax.jit, jax.vmap and jax.lax.scan.
"""

from typing import NamedTuple

import jax.numpy as jnp
from carparameters import CarParameters as p
from mbmadtrack.path_jax import PathJax, closest_point, eval_spline

DELAYSTEPS = int(round(p.Tt / p.dt))  # matches vehicledynamics_jax.DELAYSTEPS and Controller's SmithPredictor delay


# --- Pid -------------------------------------------------------------------

class PidParams(NamedTuple):
    kr: float
    Ti: float
    Td: float
    umin: float
    umax: float
    udeadneg: float
    udeadpos: float
    dt: float


class PidState(NamedTuple):
    ui: jnp.ndarray
    emk1: jnp.ndarray
    windup: jnp.ndarray  # bool


def pid_init_state() -> PidState:
    return PidState(ui=jnp.asarray(0.0), emk1=jnp.asarray(0.0), windup=jnp.asarray(False))


def pid_step(state: PidState, e, params: PidParams):
    """Mirrors mbctrl.pid.Pid.step(e)."""
    ui = jnp.where(state.windup, state.ui, state.ui + e * params.dt / params.Ti)
    ud = params.Td * (e - state.emk1) / params.dt
    u = params.kr * (e + ui + ud)
    u = u + jnp.where(u > 0.0, params.udeadpos, jnp.where(u < 0.0, params.udeadneg, 0.0))
    windup = (u < params.umin) | (u > params.umax)
    u = jnp.clip(u, params.umin, params.umax)
    return PidState(ui=ui, emk1=e, windup=windup), u


# --- SmithPredictor ----------------------------------------------------------

class SmithPredictorParams(NamedTuple):
    b1: float
    a1: float


class SmithPredictorState(NamedTuple):
    ykm1: jnp.ndarray
    y_queue: jnp.ndarray  # (DELAYSTEPS,), FIFO delay line


def smithpredictor_init_state() -> SmithPredictorState:
    return SmithPredictorState(ykm1=jnp.asarray(0.0), y_queue=jnp.zeros((max(DELAYSTEPS, 1),)))


def smithpredictor_step(state: SmithPredictorState, ukm1, params: SmithPredictorParams):
    """Mirrors mbctrl.smithpredictor.SmithPredictor.step(ukm1)."""
    yk = params.b1 * ukm1 + params.a1 * state.ykm1
    y_delayed = state.y_queue[-1]
    y_queue = jnp.roll(state.y_queue, 1).at[0].set(yk)
    return SmithPredictorState(ykm1=yk, y_queue=y_queue), yk - y_delayed


# --- PathFollowingController -------------------------------------------------

class PathFollowingParams(NamedTuple):
    lookahead: float
    ky: float
    kpsi: float
    vmin: float


def pathfollowing_init_params(lookahead=p.Tt, vmin=0.05) -> PathFollowingParams:
    return PathFollowingParams(
        lookahead=lookahead,
        ky=p.l / (p.Tw_lateral * p.Tw_lateral),
        kpsi=2.0 * p.l / p.Tw_lateral,
        vmin=vmin,
    )


def _path_reference(carx, vref, path_jax: PathJax, params: PathFollowingParams, periodic: bool):
    x = closest_point(path_jax, carx[1:3], periodic)
    x = x + vref * params.lookahead
    sref = eval_spline(path_jax.coeffs, path_jax.breakpoints, x, periodic=periodic)
    sdref = eval_spline(path_jax.dcoeffs, path_jax.breakpoints, x, periodic=periodic)
    sddref = eval_spline(path_jax.ddcoeffs, path_jax.breakpoints, x, periodic=periodic)
    psiref = jnp.arctan2(sdref[1], sdref[0])
    kapparef = (sdref[0] * sddref[1] - sdref[1] * sddref[0]) / (sdref[0] ** 2 + sdref[1] ** 2) ** 1.5
    return sref, psiref, kapparef


def _contour_error(carx, sref, psiref):
    e = jnp.array([carx[1] - sref[0], carx[2] - sref[1]])
    return -jnp.sin(psiref) * e[0] + jnp.cos(psiref) * e[1]

def pathfollowing_step(carx, vref, path_jax: PathJax, deltankm1, params: PathFollowingParams, periodic: bool = True):
    """Mirrors PathFollowingController.step(carx, vref, path); stateless, so no carry."""
    sref, psiref, kapparef = _path_reference(carx, vref, path_jax, params, periodic)
    xhat = [ vref,
            carx[1] + vref * params.lookahead * jnp.cos(carx[3]),
            carx[2] + vref * params.lookahead * jnp.sin(carx[3]),
            carx[3] + vref * params.lookahead * jnp.tan(deltankm1 * p.delta_max / p.deltan_max) / p.l ]
    ey = _contour_error(xhat, sref, psiref)
    epsi = xhat[3] - psiref
    epsi = (epsi + jnp.pi) % (2.0 * jnp.pi) - jnp.pi
    v = jnp.where(
        (vref > 0.0) & (vref < params.vmin), params.vmin,
        jnp.where((vref < 0.0) & (vref > -params.vmin), -params.vmin, vref),
    )
    deltafb = -(params.ky * ey / v + params.kpsi * epsi) / v
    deltaff = jnp.arctan(p.l * kapparef)
    delta = deltafb + deltaff
    deltan = delta * p.deltan_max / p.delta_max
    return jnp.clip(deltan, p.deltan_min, p.deltan_max)


# --- Controller (speed PID + Smith predictor + path following) --------------

class ControllerParams(NamedTuple):
    pid: PidParams
    smith: SmithPredictorParams
    pathfollowing: PathFollowingParams


class ControllerState(NamedTuple):
    pid: PidState
    smith: SmithPredictorState
    un: jnp.ndarray  # previous motor command, fed back into the Smith predictor
    deltan: jnp.ndarray  # previous steering command, used for lookahead state estimation


def controller_init_params(vmin: float = 0.05) -> ControllerParams:
    pid = PidParams(kr=p.T / (p.ku * p.Tw_speed), Ti=p.T, Td=0.0, umin=p.un_min, umax=p.un_max,
                     udeadneg=-p.kd0, udeadpos=p.kd0, dt=p.dt)
    smith = SmithPredictorParams(b1=p.ku * (1.0 - jnp.exp(-p.dt / p.T)), a1=jnp.exp(-p.dt / p.T))
    return ControllerParams(pid=pid, smith=smith, pathfollowing=pathfollowing_init_params(vmin=vmin))


def controller_init_state() -> ControllerState:
    return ControllerState(pid=pid_init_state(), smith=smithpredictor_init_state(), un=jnp.asarray(0.0), deltan=jnp.asarray(0.0))


def controller_step(state: ControllerState, x, vref, path_jax: PathJax, params: ControllerParams,
                     periodic: bool = True):
    """Mirrors ctrlpathfollow.Controller.step(x, vref, path)."""
    e = vref - x[0]
    smith_state, unsmith = smithpredictor_step(state.smith, state.un, params.smith)
    e = e - unsmith
    pid_state, un = pid_step(state.pid, e, params.pid)
    deltan = pathfollowing_step(x, vref, path_jax, state.deltan, params.pathfollowing, periodic=periodic)
    return ControllerState(pid=pid_state, smith=smith_state, un=un, deltan=deltan), un, deltan
