#!/usr/bin/env python3

import gymnasium as gym
import numpy as np
from stable_baselines3 import DDPG
from stable_baselines3.common.noise import OrnsteinUhlenbeckActionNoise
from stable_baselines3.common.callbacks import BaseCallback, EvalCallback, StopTrainingOnRewardThreshold
from gymss import ContinuousLinearStateSpaceEnv
import torch as th

class RenderCallback(BaseCallback):
    """
    Callback for rendering the environment during training.
    """
    def __init__(self, render_freq: int, verbose=0):
        super(RenderCallback, self).__init__(verbose)
        self.render_freq = render_freq

    def _on_step(self) -> bool:
        # Render the environment every `render_freq` steps
        if (self.n_calls+1) % self.render_freq == 0:
            # We access the first environment in the vectorized environment
            self.training_env.envs[0].render()
        return True

class ActionNoiseDecayCallback(BaseCallback):
    """
    Callback for exponentially decaying the action noise sigma in DDPG (Matlab style).
    """
    def __init__(self, initial_sigma: float, decay_rate: float, min_sigma: float, verbose=0):
        super().__init__(verbose)
        self.initial_sigma = initial_sigma
        self.decay_rate = decay_rate
        self.min_sigma = min_sigma

    def _on_step(self) -> bool:
        if self.model.action_noise is not None:
            # Calculate the current sigma based on exponential decay: sigma = sigma_0 * (1 - decay_rate)^t
            current_sigma = self.initial_sigma * ((1.0 - self.decay_rate) ** self.num_timesteps)
            current_sigma = max(self.min_sigma, current_sigma)
            
            # Update the sigma of the action noise
            self.model.action_noise._sigma = np.ones_like(self.model.action_noise._sigma) * current_sigma
        return True

def main():
    dotrain = True
    
    # Create the environment
    k = 3.4
    T = 0.1
    umax = 0.2
    ymin = 0.0
    ymax = k*umax

    A = np.array([[-1/T]])
    B = np.array([[k/T]])
    C = np.array([[1.0]])
    D = np.array([[0.0]])
    tend = 5.0
    dt = 0.025
    episode_steps = int(tend/dt)

    env = ContinuousLinearStateSpaceEnv(A, B, C, D, dt, tend=tend, umin=-umax, umax=umax, ymin=ymin, ymax=ymax)

    if dotrain:
        # Defing agent parameters
        batch_size = 64
        learning_starts = 2*batch_size # initial steps with no learning, to fill the replay buffer
        buffer_size = 1_000_000
        tau = 0.005 # 0.1 target smooth factor for soft update of target networks
        gamma = 0.99 # discount factor
        learning_rate = 1e-3 

        # Define action noise for exploration (Matlab parameters)
        n_actions = env.action_space.shape[0]
        initial_sigma = 0.05
        decay_rate = 1e-5
        min_sigma = 0.0
        theta = 0.15 # mean attraction constant
        
        action_noise = OrnsteinUhlenbeckActionNoise(
            mean=np.zeros(n_actions), 
            sigma=initial_sigma * np.ones(n_actions),
            theta=theta
        )

        # Define policy kwargs for the MLP architecture
        policy_kwargs = dict(
            net_arch=dict(pi=[], qf=[256, 256]), # Actor (pi) and Critic (qf) architectures
            activation_fn=th.nn.ReLU
        )

        # Create the DDPG agent
        model = DDPG("MlpPolicy", env, action_noise=action_noise, verbose=1,
                     tensorboard_log="./ddpg_tensorboard/", 
                     batch_size=batch_size, learning_starts=learning_starts,
                     buffer_size=buffer_size, tau=tau, gamma=gamma,
                     learning_rate=learning_rate,
                     policy_kwargs=policy_kwargs
                     )

        # Print the actor and critic networks
        print("Actor Network Architecture:")
        print(model.actor)
        print("\nCritic Network Architecture:")
        print(model.critic)

        # Create the render callback
        render_callback = RenderCallback(render_freq=episode_steps)

        # Train the agent
        episodes = 1000
        total_timesteps = episodes * episode_steps
        
        # Create the noise decay callback
        noise_decay_callback = ActionNoiseDecayCallback(
            initial_sigma=initial_sigma, 
            decay_rate=decay_rate, 
            min_sigma=min_sigma
        )

        # Create the callback to stop training when a reward threshold is reached
        reward_threshold = -0.5 # Set your desired cumulative reward threshold here
        stop_train_callback = StopTrainingOnRewardThreshold(reward_threshold=reward_threshold, verbose=1)
        
        eval_callback = EvalCallback(
            env, 
            callback_on_new_best=stop_train_callback, 
            eval_freq=episode_steps, # Evaluate at the end of every episode
            best_model_save_path="./best_model/", 
            verbose=1
        )

        model.learn(
            total_timesteps=total_timesteps, 
            tb_log_name="first_run", 
            callback=[render_callback, noise_decay_callback, eval_callback]
        )

        # Save the trained model
        model.save("ddpg_continuous_linear")

    # Load the trained model (optional, for demonstration)
    model = DDPG.load("ddpg_continuous_linear")

    # Evaluate the trained agent
    obs, _ = env.reset()
    episodes = 10
    for _ in range(episodes * episode_steps):
        action, _ = model.predict(obs, deterministic=True)
        obs, reward, done, truncated, info = env.step(action)
        if done or truncated:
            env.render()
            obs, _ = env.reset()

if __name__ == "__main__":
    main()