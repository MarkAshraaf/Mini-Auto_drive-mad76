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
        initial_state=None,
        y_ref=None,
        w_e: float = 1.0,
        w_u: float = 0.001,
        w_x: float = 0.0,
        goal_tolerance: float | None = None,
        reward_clip: float | None = None,
    ):
        """
        Initializes the continuous-time linear state space environment.

        Parameters:
        - A (numpy array): State transition matrix
        - B (numpy array): Input matrix
        - C (numpy array): Output matrix
        - D (numpy array): Feedforward matrix
        - initial_state (numpy array, optional): Initial state of the system
        """
        super(ContinuousLinearStateSpaceEnv, self).__init__()

        self.A = A
        self.B = B
        self.C = C
        self.D = D
        self.dt = dt
        self.t = 0.0

        self.state = initial_state if initial_state is not None else np.zeros(A.shape[0])

        # Reward configuration
        n_obs = C.shape[0]
        self.y_ref = (
            np.zeros(n_obs) if y_ref is None else np.array(y_ref, dtype=float).reshape(n_obs,)
        )
        self.w_e = float(w_e)   # error (output vs setpoint)
        self.w_u = float(w_u)   # action magnitude
        self.w_x = float(w_x)   # state magnitude
        self.goal_tolerance = goal_tolerance
        self.reward_clip = reward_clip

        # Use 1D shapes expected by SB3 for actions/observations
        n_actions = B.shape[1]
        n_obs = C.shape[0]
        self.action_space = spaces.Box(low=-1.0, high=1.0, shape=(n_actions,), dtype=np.float32)
        self.observation_space = spaces.Box(low=-np.inf, high=np.inf, shape=(n_obs,), dtype=np.float32)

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
        # Use a numerical solver to integrate the continuous-time dynamics
        sol = solve_ivp(self.dynamics, [0, self.dt], self.state, args=(action,), method='RK45')

        # Update the state using the final solution
        self.state = sol.y[:, -1]
        self.t = self.t + self.dt

        # Compute the observation based on the output matrix
        observation = np.dot(self.C, self.state) + np.dot(self.D, action)

        # Customizable continuous-control reward
        reward = self._compute_reward(observation, action)

        # In this simple example, the episode termination is controlled externally
        terminated = False
        truncated = False

        info = {}

        return observation, reward, terminated, truncated, info

    def _compute_reward(self, observation, action) -> float:
        # Penalize output error to setpoint, action magnitude, and optionally state magnitude
        e = observation.reshape(-1) - self.y_ref
        r = - (
            self.w_e * float(np.dot(e, e)) +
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
        
        self.state = np.zeros_like(self.state)

        # Choose a small time step for the integration
        self.t = 0

        # Integrate the dynamics over a short time to get the initial observation
        sol = solve_ivp(self.dynamics, [0, self.dt], self.state, args=(np.zeros_like(self.action_space.sample()),), method='RK45')
        observation = np.dot(self.C, sol.y[:, -1]) + np.dot(self.D, np.zeros(self.B.shape[1]))

        info = {}
        return observation, info

    def render(self, mode='human'):
        """
        Renders the environment using matplotlib.

        Parameters:
        - mode (str): Rendering mode
        """

        if mode == 'human':

            # Check if member fig is defined
            if not hasattr(self, 'figln'):
                self.fig, self.ax = plt.subplots()
                self.figln, = self.ax.plot(np.array([self.t]), np.array([self.state[0]]), 'b.', animated=True)
                self.ax.autoscale(enable=True, axis='both', tight=True)
                plt.show(block=False)
                plt.pause(0.001)
                self.bg = self.fig.canvas.copy_from_bbox(self.fig.bbox)
                self.fig.canvas.draw()
                self.ax.draw_artist(self.figln)
                self.fig.canvas.blit(self.fig.bbox)
            else:
                self.fig.canvas.restore_region(self.bg)
                datax = np.append(self.figln.get_xdata(), self.t)
                datay = np.append(self.figln.get_ydata(), self.state[0])
                self.figln.set_xdata(datax)
                self.figln.set_ydata(datay)
                self.ax.set_xlim(datax.min(), datax.max())
                self.ax.set_ylim(datay.min(), datay.max())
                self.ax.draw_artist(self.figln)
                self.fig.canvas.blit(self.fig.bbox)
                self.fig.canvas.flush_events()
                plt.pause(0.001)
                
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
    for t in tarr:
        env.step(np.array([1]))
        env.render()

