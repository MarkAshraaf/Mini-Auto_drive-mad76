from __future__ import annotations

from typing import Tuple

import jax
import jax.numpy as jnp
from flax import struct


@struct.dataclass
class ReedsSheppState:
    """Continuous state for a car in SE(2)."""

    x: jax.Array  # scalar
    y: jax.Array  # scalar
    theta: jax.Array  # scalar (rad)


@struct.dataclass
class ReedsSheppControl:
    """Control input.

    v: longitudinal speed (m/s), can be negative (reverse).
    kappa: curvature (1/m). With wheelbase L and steering angle delta,
           kappa = tan(delta) / L.
    """

    v: jax.Array  # scalar
    kappa: jax.Array  # scalar


def _wrap_angle(theta: jax.Array) -> jax.Array:
    # Map to (-pi, pi]
    return (theta + jnp.pi) % (2.0 * jnp.pi) - jnp.pi


def reeds_shepp_ode(state: ReedsSheppState, control: ReedsSheppControl) -> ReedsSheppState:
    r"""Reeds–Shepp continuous-time dynamics.

    \dot{x} = v cos(theta)
    \dot{y} = v sin(theta)
    \dot{theta} = v * kappa

    Notes:
    - Reverse is allowed via v < 0.
    - kappa is curvature; no explicit wheelbase needed in this form.
    """

    dx = control.v * jnp.cos(state.theta)
    dy = control.v * jnp.sin(state.theta)
    dtheta = control.v * control.kappa
    return ReedsSheppState(x=dx, y=dy, theta=dtheta)


def rk4_step(
    f,
    state: ReedsSheppState,
    control: ReedsSheppControl,
    dt: float | jax.Array,
) -> ReedsSheppState:
    """Classic RK4 integrator step for a state dataclass.

    Works with pytree states (like flax.struct.dataclass) by using tree_map.
    """

    dt = jnp.asarray(dt)

    k1 = f(state, control)

    def add_scaled(s, k, a):
        return jax.tree.map(lambda si, ki: si + a * ki, s, k)

    k2 = f(add_scaled(state, k1, 0.5 * dt), control)
    k3 = f(add_scaled(state, k2, 0.5 * dt), control)
    k4 = f(add_scaled(state, k3, dt), control)

    next_state = jax.tree.map(
        lambda si, k1i, k2i, k3i, k4i: si + (dt / 6.0) * (k1i + 2.0 * k2i + 2.0 * k3i + k4i),
        state,
        k1,
        k2,
        k3,
        k4,
    )

    return ReedsSheppState(
        x=next_state.x,
        y=next_state.y,
        theta=_wrap_angle(next_state.theta),
    )


def action_to_control_discrete(
    action: jax.Array,
    v_max: float,
    kappa_max: float,
) -> ReedsSheppControl:
    """Maps a discrete action index to (v, kappa).

    Action set (6 actions):
    0: +v, -k
    1: +v,  0
    2: +v, +k
    3: -v, -k
    4: -v,  0
    5: -v, +k
    """

    action = jnp.asarray(action).astype(jnp.int32)
    v = jnp.where(action < 3, v_max, -v_max)

    kappa = jnp.select(
        [action % 3 == 0, action % 3 == 1, action % 3 == 2],
        [-kappa_max, 0.0, kappa_max],
        default=0.0,
    )
    return ReedsSheppControl(v=jnp.asarray(v, dtype=jnp.float32), kappa=jnp.asarray(kappa, dtype=jnp.float32))


def state_to_obs(state: ReedsSheppState) -> jax.Array:
    """Observation: (x, y, cos(theta), sin(theta))."""

    return jnp.stack([state.x, state.y, jnp.cos(state.theta), jnp.sin(state.theta)], axis=0).astype(jnp.float32)


def goal_error(state: ReedsSheppState, goal: Tuple[float, float, float]) -> Tuple[jax.Array, jax.Array]:
    """Returns (position_error, heading_error_abs)."""

    gx, gy, gtheta = goal
    dx = state.x - jnp.asarray(gx)
    dy = state.y - jnp.asarray(gy)
    pos_err = jnp.sqrt(dx * dx + dy * dy)
    head_err = jnp.abs(_wrap_angle(state.theta - jnp.asarray(gtheta)))
    return pos_err, head_err
