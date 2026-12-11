#!/usr/bin/env python3

import gymnasium as gym
from gymnasium import spaces
import numpy as np
from scipy.integrate import solve_ivp
import matplotlib.pyplot as plt

class ContinuousLinearStateSpaceEnv(gym.Env):
    def __init__(
        self,
        A,
        B,
        C,
        D,
        dt,
        x0 = None,
        tend = np.inf,
        umin = -np.inf,
        umax = np.inf,
        ymin = -np.inf,
        ymax = np.inf,
        actionscale = 1.2,
        y_ref = None,
        w_e: float = 1.0,
        w_u: float = 0.0,
        w_x: float = 0.0,
        goal_tolerance: float | None = None,
        reward_clip: float | None = None,
        rtol: float = 1e-6,
        atol: float = 1e-6,
    ):
        """
        Initializes the continuous-time linear state space environment.

        Parameters:
        - A (numpy array): State transition matrix
        - B (numpy array): Input matrix
        - C (numpy array): Output matrix
        - D (numpy array): Feedforward matrix
        - dt (float): Sampling time
        - x0 (numpy array, optional): Initial state of the system
        """
        super(ContinuousLinearStateSpaceEnv, self).__init__()

        self.A = A
        self.B = B
        self.C = C
        self.D = D
        self.dt = dt
        self.t = 0.0

        self.x0 = x0 if x0 is not None else np.zeros(A.shape[0])
        self.state = self.x0.copy()
        self.tend = tend
        self.umin = umin
        self.umax = umax
        self.ymin = ymin
        self.ymax = ymax
        self.actionscale = actionscale

        # Reward configuration
        n_obs = C.shape[0]
        self.y_ref = y_ref if y_ref is not None else np.zeros(n_obs)
        self.w_e = float(w_e)   # error (output vs setpoint)
        self.w_u = float(w_u)   # action magnitude
        self.w_x = float(w_x)   # state magnitude
        self.goal_tolerance = goal_tolerance
        self.reward_clip = reward_clip

        # Numerical solver tolerances
        self.rtol = rtol
        self.atol = atol

        # History for rendering
        self.history_t = []
        self.history_u = []
        self.history_y = []
        self.history_y_ref = []
        self.history_reward = []

        # Use 1D shapes expected by SB3 for actions/observations
        n_actions = B.shape[1]
        n_obs = C.shape[0]
        self.action_space = spaces.Box(low=self.umin, high=self.umax, shape=(n_actions,), dtype=np.float32)
        
        obs_low = np.concatenate([np.full(n_obs, self.ymin), np.full(n_obs, self.ymin)])
        obs_high = np.concatenate([np.full(n_obs, self.ymax), np.full(n_obs, self.ymax)])
        self.observation_space = spaces.Box(low=obs_low, high=obs_high, dtype=np.float32)

    def dynamics(self, t, y, u):
        """
        Defines the continuous-time dynamics of the system.

        Parameters:
        - t (float): Current time
        - y (numpy array): Current state
        - u (numpy array): Current action

        Returns:
        - dydt (numpy array): Derivative of the state
        """
        dydt = np.dot(self.A, y) + np.dot(self.B, u)
        return dydt

    def step(self, action):
        """
        Takes a step in the environment.

        Parameters:
        - action (numpy array): The action to be taken

        Returns:
        - observation (numpy array): The new state
        - reward (float): The reward for the current step (could be based on a custom reward function)
        - terminated (bool): Whether the episode terminated naturally
        - truncated (bool): Whether the episode was truncated due to time limit
        - info (dict): Additional information
        """
        # Clip the action to the defined limits
        # Scale action because of tanh activation layer saturation
        action = np.clip(action * self.actionscale, self.umin, self.umax)

        # Use a numerical solver to integrate the continuous-time dynamics
        sol = solve_ivp(self.dynamics, [0, self.dt], self.state, args=(action,), method='RK45', rtol=self.rtol, atol=self.atol)

        # Update the state using the final solution
        self.state = sol.y[:, -1]
        self.t = self.t + self.dt

        # Compute the observation based on the output matrix
        y = np.dot(self.C, self.state) + np.dot(self.D, action)
        observation = np.concatenate([y, self.y_ref]).astype(np.float32)

        # Customizable continuous-control reward
        reward = self._compute_reward(y, action)

        # Store history for rendering
        if hasattr(self, 'history_t'):
            self.history_t.append(self.t)
            self.history_u.append(action[0])
            self.history_y.append(self.state[0])
            self.history_y_ref.append(self.y_ref[0])
            self.history_reward.append(reward)

        
        # In this simple example, the episode termination is controlled externally
        terminated = False
        truncated = False

        # Add a time limit to truncate the episode
        if self.t >= self.tend:
            truncated = True

        info = {}

        return observation, reward, terminated, truncated, info

    def _compute_reward(self, y, action) -> float:
        # Penalize output error to setpoint, action magnitude, and optionally state magnitude
        e = y.reshape(-1) - self.y_ref
        r = - (
            self.w_e * float(np.sqrt(np.dot(e, e))) +
            self.w_u * float(np.dot(action, action)) +
            self.w_x * float(np.dot(self.state, self.state))
        )
        if self.goal_tolerance is not None and np.linalg.norm(e) < self.goal_tolerance:
            r += 1.0  # small bonus when close to setpoint
        if self.reward_clip is not None:
            r = float(np.clip(r, -self.reward_clip, self.reward_clip))
        return float(r)

    def reset(self, seed=None, options=None):
        """
        Resets the environment to its initial state.

        Parameters:
        - seed (int, optional): Random seed for reproducibility
        - options (dict, optional): Additional options

        Returns:
        - observation (numpy array): The initial state
        - info (dict): Additional information
        """
        # Set the seed if provided
        if seed is not None:
            np.random.seed(seed)
        
        self.state = self.x0.copy()
        self.t = 0.0
        
        # Sample a new random y_ref if it wasn't explicitly provided during initialization
        if self.ymin >= -np.inf and self.ymax < np.inf:
            self.state[0] = np.random.uniform(self.ymin, self.ymax)  # Randomize initial speed if within bounds
            self.y_ref = np.random.uniform(self.ymin, self.ymax, size=self.y_ref.shape)

        y = np.dot(self.C, self.state)
        observation = np.concatenate([y, self.y_ref]).astype(np.float32)

        # Store history for rendering
        self.history_t = [self.t]
        self.history_u = [0.0]
        self.history_y = [self.state[0]]
        self.history_y_ref = [self.y_ref[0]]
        self.history_reward = [0.0]
        
        info = {}
        return observation, info

    def render(self, mode='human'):
        """
        Renders the environment using matplotlib.

        Parameters:
        - mode (str): Rendering mode
        """

        if mode == 'human':
            # Render the entire episode history at once
            if not hasattr(self, 'fig'):
                self.fig, self.ax = plt.subplots()
            
            self.ax.clear()
            self.ax.plot(self.history_t, self.history_u, 'r-', label='Action (u)')
            self.ax.plot(self.history_t, self.history_y, 'b-', label='Output (y)')
            self.ax.plot(self.history_t, self.history_y_ref, 'b--', label='Reference (y_ref)')
            self.ax.plot(self.history_t, self.history_reward, 'm-', label='Reward (reward)')
            self.ax.set_xlabel('Time (s)')
            self.ax.set_ylabel('Value')
            self.ax.legend()
            self.ax.grid(True)
            self.ax.autoscale(enable=True, axis='both', tight=False)
            
            plt.draw()
            plt.pause(1)
                
        else:
            super(ContinuousLinearStateSpaceEnv, self).render(mode=mode)


if __name__ == "__main__":
    k = 1
    T = 0.1
    D = 0.1

    A = np.array([[0, 1],
                  [-1/(T*T), -2*D/T]])
    B = np.array([[0],
                  [k/(T*T)]])
    C = np.array([[1, 0]])
    D = np.array([[0]])
    dt = 0.01
    tarr = np.arange(0, 10, dt)
    env = ContinuousLinearStateSpaceEnv(A, B, C, D, dt)
    for episode in range(3):
        u = np.random.uniform(0.0, 1.0)
        for t in tarr:
            env.step(np.array([u]))
        env.render()
        env.reset()

