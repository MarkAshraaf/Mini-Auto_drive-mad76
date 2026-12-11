import math
import numpy as np
import gymnasium as gym
from gymnasium import spaces

try:
    from numba import njit
except ImportError as e:
    raise ImportError(
        "Numba is required for the JIT Pendulum env. Install with: pip install numba"
    ) from e


@njit(cache=True)
def _angle_normalize(x: float) -> float:
    return ((x + math.pi) % (2.0 * math.pi)) - math.pi


@njit(cache=True)
def _pendulum_step(theta, theta_dot, u, g, m, l, dt, max_speed, max_torque):
    # Clip action.
    if u > max_torque:
        u = max_torque
    elif u < -max_torque:
        u = -max_torque

    # Reward (same shape as Gymnasium Pendulum).
    th = _angle_normalize(theta)
    costs = th * th + 0.1 * theta_dot * theta_dot + 0.001 * u * u
    reward = -costs

    # Dynamics (matches classic Pendulum formulation).
    new_theta_dot = theta_dot + (3.0 * g / (2.0 * l) * math.sin(theta) + 3.0 / (m * l * l) * u) * dt
    if new_theta_dot > max_speed:
        new_theta_dot = max_speed
    elif new_theta_dot < -max_speed:
        new_theta_dot = -max_speed

    new_theta = theta + new_theta_dot * dt
    return new_theta, new_theta_dot, reward


class NumbaPendulumEnv(gym.Env):
    metadata = {"render_modes": [], "render_fps": 20}

    def __init__(
        self,
        *,
        max_episode_steps: int = 200,
        g: float = 10.0,
        m: float = 1.0,
        l: float = 1.0,
        dt: float = 0.05,
        max_speed: float = 8.0,
        max_torque: float = 2.0,
        render_mode=None,
        **_ignored,
    ):
        super().__init__()
        if render_mode is not None:
            raise ValueError("NumbaPendulumEnv is CPU/JIT-only and does not implement rendering. Use Gym Pendulum for videos.")

        self.max_episode_steps = int(max_episode_steps)
        self.g = float(g)
        self.m = float(m)
        self.l = float(l)
        self.dt = float(dt)
        self.max_speed = float(max_speed)
        self.max_torque = float(max_torque)

        self.action_space = spaces.Box(
            low=np.array([-self.max_torque], dtype=np.float32),
            high=np.array([self.max_torque], dtype=np.float32),
            dtype=np.float32,
        )
        self.observation_space = spaces.Box(
            low=np.array([-1.0, -1.0, -self.max_speed], dtype=np.float32),
            high=np.array([1.0, 1.0, self.max_speed], dtype=np.float32),
            dtype=np.float32,
        )

        self._theta = 0.0
        self._theta_dot = 0.0
        self._t = 0

    def reset(self, *, seed=None, options=None):
        super().reset(seed=seed)
        self._t = 0
        self._theta = float(self.np_random.uniform(-math.pi, math.pi))
        self._theta_dot = float(self.np_random.uniform(-1.0, 1.0))
        obs = np.array([math.cos(self._theta), math.sin(self._theta), self._theta_dot], dtype=np.float32)
        return obs, {}

    def step(self, action):
        a0 = float(action[0]) if isinstance(action, (list, tuple, np.ndarray)) else float(action)

        self._theta, self._theta_dot, reward = _pendulum_step(
            self._theta,
            self._theta_dot,
            a0,
            self.g,
            self.m,
            self.l,
            self.dt,
            self.max_speed,
            self.max_torque,
        )

        self._t += 1
        terminated = False
        truncated = self._t >= self.max_episode_steps
        obs = np.array([math.cos(self._theta), math.sin(self._theta), self._theta_dot], dtype=np.float32)
        info = {}
        return obs, float(reward), terminated, truncated, info