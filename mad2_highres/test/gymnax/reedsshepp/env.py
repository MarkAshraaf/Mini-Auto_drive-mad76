from __future__ import annotations

from typing import Dict, Tuple

import jax
import jax.numpy as jnp
from flax import struct

from .dynamics import (
    ReedsSheppState,
    action_to_control_discrete,
    goal_error,
    rk4_step,
    reeds_shepp_ode,
    state_to_obs,
)


@struct.dataclass
class ReedsSheppEnvParams:
    """Environment parameters.

    This is intentionally small and JIT-friendly.
    """

    dt: float = 0.05
    v_max: float = 1.0
    kappa_max: float = 1.0
    max_steps: int = 200

    # Episode termination / task
    goal_x: float = 5.0
    goal_y: float = 0.0
    goal_theta: float = 0.0
    goal_pos_tol: float = 0.25
    goal_theta_tol: float = 0.25

    # Safety bounds (optional termination)
    x_min: float = -10.0
    x_max: float = 10.0
    y_min: float = -10.0
    y_max: float = 10.0


@struct.dataclass
class ReedsSheppEnvState:
    car: ReedsSheppState
    step: jax.Array  # int32


class ReedsSheppEnv:
    """A minimal Gymnax-style env wrapper for Reeds–Shepp dynamics.

    API:
      reset(rng, params) -> obs, env_state
      step(rng, env_state, action, params) -> obs, env_state, reward, done, info

    Discrete actions (num_actions=6): forward/backward × left/straight/right.
    """

    num_actions: int = 6

    def reset(self, rng: jax.Array, params: ReedsSheppEnvParams) -> Tuple[jax.Array, ReedsSheppEnvState]:
        # Start near origin with a small random heading.
        rng, kx, ky, kt = jax.random.split(rng, 4)
        x0 = jax.random.uniform(kx, (), minval=-0.5, maxval=0.5)
        y0 = jax.random.uniform(ky, (), minval=-0.5, maxval=0.5)
        t0 = jax.random.uniform(kt, (), minval=-jnp.pi, maxval=jnp.pi)
        car = ReedsSheppState(x=x0.astype(jnp.float32), y=y0.astype(jnp.float32), theta=t0.astype(jnp.float32))
        env_state = ReedsSheppEnvState(car=car, step=jnp.array(0, dtype=jnp.int32))
        obs = state_to_obs(car)
        return obs, env_state

    def step(
        self,
        rng: jax.Array,
        state: ReedsSheppEnvState,
        action: jax.Array,
        params: ReedsSheppEnvParams,
    ) -> Tuple[jax.Array, ReedsSheppEnvState, jax.Array, jax.Array, Dict]:
        del rng  # dynamics are deterministic given action

        ctrl = action_to_control_discrete(action, v_max=params.v_max, kappa_max=params.kappa_max)
        next_car = rk4_step(reeds_shepp_ode, state.car, ctrl, params.dt)
        next_step = state.step + jnp.array(1, dtype=jnp.int32)
        next_state = ReedsSheppEnvState(car=next_car, step=next_step)

        # Task: reach goal pose. Reward is shaped (negative errors).
        pos_err, head_err = goal_error(next_car, (params.goal_x, params.goal_y, params.goal_theta))
        reward = -(pos_err + 0.1 * head_err).astype(jnp.float32)

        # Termination
        reached = (pos_err <= params.goal_pos_tol) & (head_err <= params.goal_theta_tol)
        oob = (next_car.x < params.x_min) | (next_car.x > params.x_max) | (next_car.y < params.y_min) | (next_car.y > params.y_max)
        timeout = next_step >= jnp.array(params.max_steps, dtype=jnp.int32)
        done = (reached | oob | timeout).astype(jnp.bool_)

        obs = state_to_obs(next_car)
        info = {
            "pos_err": pos_err,
            "head_err": head_err,
            "reached": reached,
            "oob": oob,
            "timeout": timeout,
        }
        return obs, next_state, reward, done, info
