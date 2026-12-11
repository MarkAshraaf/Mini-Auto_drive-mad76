"""Reeds–Shepp (car-like) dynamics and Gymnax-style environment.

This package provides:
- JAX-native continuous-time dynamics for a car with reversible velocity.
- A numerically stable RK4 integrator.
- A small Gymnax-compatible environment wrapper (reset/step signature).
"""

from .dynamics import ReedsSheppControl, ReedsSheppState, rk4_step, reeds_shepp_ode
from .env import ReedsSheppEnv, ReedsSheppEnvParams, ReedsSheppEnvState

__all__ = [
    "ReedsSheppControl",
    "ReedsSheppState",
    "rk4_step",
    "reeds_shepp_ode",
    "ReedsSheppEnv",
    "ReedsSheppEnvParams",
    "ReedsSheppEnvState",
]
