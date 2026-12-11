#!/usr/bin/env python3

#
# @brief PettingZoo ParallelEnv wrapping a flexible number of CarsysTrack cars
#
# Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
#
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
# PURPOSE. See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

import os
import sys

_MBMADCAR_DIR = os.path.dirname(os.path.abspath(__file__))
if _MBMADCAR_DIR not in sys.path:
    sys.path.insert(0, _MBMADCAR_DIR)

import functools
import types

import gymnasium as gym
import numpy as np
from gymnasium.vector import VectorEnv
from gymnasium.vector.utils import batch_space, concatenate, create_empty_array
from pettingzoo import ParallelEnv
from pettingzoo.utils import parallel_to_aec

from mbmadcar.carsys_track import CarsysTrackEnv
from mbmadcar.ctrlpathfollow import Controller
from mbmadtrack.path import Path

from carparameters import CarParameters as p

DEFAULT_NUM_CARS = 4
class CarsysTrackZooEnv(ParallelEnv):
    """
    PettingZoo ParallelEnv of `num_cars` independent CarsysTrackEnv cars driving
    on the same track. Cars do not physically interact (no collision avoidance,
    to be added later); cooperation only happens through a shared team reward
    that rewards the whole team for keeping a rectangular grid formation that
    moves along the track.
    """

    metadata = {"name": "carsys_track_zoo_v0", "render_modes": ["human"], "is_parallelizable": True}

    def __init__(
        self,
        num_cars: int = DEFAULT_NUM_CARS,
        track_file: str | None = None,
        delaysteps: int | None = None,
    ):
        self.num_cars = num_cars
        self.delaysteps = delaysteps
        
        self.possible_agents = [f"car_{i}" for i in range(num_cars)]
        self.agents = list(self.possible_agents)
        # dummy non-None target_pos so observation_space includes the target-tracking
        # dims (7); the actual value is overwritten every reset/step by _update_grid_targets
        self.envs = {
            agent: CarsysTrackEnv(
                track_file=track_file,
                target_pos=None,
                carid=i,
                delaysteps=delaysteps,
                numothercars=num_cars - 1,
            )
            for i, agent in enumerate(self.possible_agents)
        }
        self.track = self.envs[self.possible_agents[0]].track
        self._viewer = None

    @functools.lru_cache(maxsize=None)
    def observation_space(self, agent):
        return self.envs[agent].observation_space

    @functools.lru_cache(maxsize=None)
    def action_space(self, agent):
        return self.envs[agent].action_space

    def reset(self, seed=None, options=None):
        self.agents = list(self.possible_agents)
        if options is None:
            target_pos = None
        else:
            target_pos = options.get("target_pos", self.target_pos)
        for i, agent in enumerate(self.agents):
            agent_seed = None if seed is None else seed + i
            # loop until there is no collision
            for j in range(100):
                #print(f"Resetting {agent} (attempt {j+1}/100) with seed {agent_seed}")
                self.envs[agent].reset(seed=agent_seed, options=options)
                collision = False
                for other_agent in self.agents[:i]:
                    if self.envs[agent].vehdyn.detect_collision(self.envs[other_agent].vehdyn):
                        collision = True # collision in starting positions, try again                        
                    if (target_pos is not None
                        and np.abs(self.envs[agent].target_pos[0] - self.envs[other_agent].target_pos[0]) < p.boxsize[0] * 2.0
                        and np.abs(self.envs[agent].target_pos[1] - self.envs[other_agent].target_pos[1]) < p.boxsize[1] * 2.0):
                        collision = True # target positions too close, try again
                if not collision:
                    break
        
        observations, infos = {}, {}
        for agent in self.agents:
            env = self.envs[agent]
            env._update_obs()  # refresh obs/reward using the just-assigned grid target_pos
            observations[agent] = env.get_obs(cars=list(self.envs.values()))
            infos[agent] = {}
        return observations, infos

    def step(self, actions):
        observations, rewards, terminations, truncations, infos = {}, {}, {}, {}, {}
        for agent in self.agents:
            obs, reward, terminated, truncated, info = self.envs[agent].step(actions[agent], cars=self.envs.values())
            observations[agent] = obs
            rewards[agent] = reward
            terminations[agent] = terminated
            truncations[agent] = truncated
            infos[agent] = info

        collision_flags = self.detect_collisions()
        for agent in self.agents:
            infos[agent]["collision"] = collision_flags[agent]
            if collision_flags[agent]:
                rewards[agent] = p.reward_collision
                #terminations[agent] = True

        # fully cooperative: every car receives the same team reward (mean of the
        # individual track-following/formation rewards)
        # team_reward = float(np.mean(list(rewards.values()))) if rewards else 0.0
        # for agent in self.agents:
        #     rewards[agent] = team_reward

        episode_done = any(truncations.values()) or all(terminations.values())
        if episode_done:
            truncations = {agent: True for agent in self.agents}
            self.agents = []

        return observations, rewards, terminations, truncations, infos

    def detect_collisions(self):
        """Update and return collision flags without changing vehicle dynamics."""
        collision_flags = {
            agent: False
            for agent in self.possible_agents
        }

        vehicles = list(self.envs.items())
        for index, (ego_agent, ego_env) in enumerate(vehicles):
            for other_agent, other_env in vehicles[index + 1:]:
                if ego_env.vehdyn.detect_collision(other_env.vehdyn):
                    collision_flags[ego_agent] = True
                    collision_flags[other_agent] = True

        for agent, collision in collision_flags.items():
            self.envs[agent].vehdyn.rendercollision = collision
        return collision_flags

    def render(self, viewer=None):
        if viewer is None:
            if self._viewer is None:
                self._viewer = self.track.open_viewer()
            viewer = self._viewer
        viewer.user_scn.ngeom = 0
        self.track.render(viewer=viewer)
        self.detect_collisions()
        for agent in self.possible_agents:
            self.envs[agent].render(mode="human", viewer=viewer)
                
        viewer.sync()
        return None

    def close(self):
        if self._viewer is not None:
            self._viewer.close()
            self._viewer = None
        for env in self.envs.values():
            env.close()

    def state(self):
        return np.concatenate([self.envs[agent].get_obs() for agent in self.possible_agents])


class CarsysTrackZooVectorEnv(VectorEnv):
    """Presents a `CarsysTrackZooEnv` (N physically-interacting cars) as a single
    Gymnasium vector env, one row per car.

    Each car keeps its own observation/action/reward (no sharing), while RLlib treats
    the whole team as one vectorized single-agent env with `num_envs == num_cars`. A
    single shared RLModule (e.g. one DreamerV3 world model/actor/critic) is thus applied
    identically to every car's row, with each row's own recurrent state - giving
    parameter sharing across cars without any multi-agent policy-mapping machinery.

    All cars share one global episode boundary (`CarsysTrackZooEnv` truncates every
    car together), so autoreset (Gymnasium's `NEXT_STEP` convention) resets the whole
    team at once on the step following termination/truncation, rather than per row.

    `scripted_prob` optionally swaps a random subset of cars, freshly re-drawn every
    episode, from the (shared) Dreamer policy over to the classical `Controller`
    path-follower (`mbmadcar.ctrlpathfollow`) for that whole episode. The override is
    applied in-place on the incoming `actions` array in `step()`, so RLlib's per-row
    action logging (recorded from that same array before `step()` was called) stays
    truthful to what was actually applied - only the world model sees these rows'
    real (scripted) actions; DreamerV3's actor/critic losses use freshly dreamed
    actions, not replayed ones, so they are unaffected by scripted rows.
    """

    metadata = {"autoreset_mode": gym.vector.AutoresetMode.NEXT_STEP}

    def __init__(
        self,
        num_cars: int = DEFAULT_NUM_CARS,
        track_file: str | None = None,
        delaysteps: int | None = None,
        render_mode: str | None = None,
        scripted_prob: float = 0.0,
        scripted_vref_range: tuple[float, float] = (0.2, 0.4),
        scripted_alpha_range: tuple[float, float] = (0.0, 1.0)
    ):
        self.zoo = CarsysTrackZooEnv(num_cars=num_cars, track_file=track_file, delaysteps=delaysteps)
        self.render_mode = render_mode
        self.num_envs = num_cars
        self.scripted_prob = scripted_prob
        self.scripted_vref_range = scripted_vref_range
        self.scripted_alpha_range = scripted_alpha_range
        self._scripted_controllers: dict[str, Controller] = {}
        self._scripted_vrefs: dict[str, float] = {}
        self._scripted_paths: dict[str, Path] = {}
        
        self.single_observation_space = self.zoo.observation_space(self.zoo.possible_agents[0])
        self.single_action_space = self.zoo.action_space(self.zoo.possible_agents[0])
        self.observation_space = batch_space(self.single_observation_space, self.num_envs)
        self.action_space = batch_space(self.single_action_space, self.num_envs)

        self._observations = create_empty_array(self.single_observation_space, n=self.num_envs, fn=np.zeros)
        self._needs_reset = True
        self._offscreen = None

    def reset(self, *, seed=None, options=None):
        if isinstance(seed, list):
            seed = seed[0] if seed else None
        observations, infos = self.zoo.reset(seed=seed, options=options)

        # Freshly (re-)draw, per car, which cars are classically-controlled this episode.
        rng = np.random.default_rng(seed)
        self._scripted_controllers = {}
        self._scripted_vrefs = {}
        self._scripted_paths = {}
        if self.scripted_prob > 0.0:
            for agent in self.zoo.possible_agents:
                if rng.random() < self.scripted_prob:
                    self._scripted_controllers[agent] = Controller()
                    self._scripted_vrefs[agent] = rng.uniform(*self.scripted_vref_range)
                    alpha = rng.uniform(*self.scripted_alpha_range)
                    self._scripted_paths[agent] = self.zoo.track.get_path(alpha=alpha)
        self._observations = concatenate(
            self.single_observation_space,
            [observations[agent] for agent in self.zoo.possible_agents],
            self._observations,
        )
        self._needs_reset = False
        return np.copy(self._observations), {}

    def step(self, actions):
        if self._needs_reset:
            # Whole-team autoreset (NEXT_STEP): ignore the given actions this step.
            observations, _ = self.reset()
            rewards = np.zeros((self.num_envs,), dtype=np.float64)
            terminations = np.zeros((self.num_envs,), dtype=np.bool_)
            truncations = np.zeros((self.num_envs,), dtype=np.bool_)
            return observations, rewards, terminations, truncations, {}

        # Override scripted cars' actions in place (same array RLlib already logged
        # as the "policy" action), so the classical controller actually drives them.
        for i, agent in enumerate(self.zoo.possible_agents):
            controller = self._scripted_controllers.get(agent)
            if controller is not None:
                un, deltan = controller.step(self.zoo.envs[agent].vehdyn.x, self._scripted_vrefs[agent], self._scripted_paths[agent])
                actions[i] = [un, deltan]

        action_dict = {agent: actions[i] for i, agent in enumerate(self.zoo.possible_agents)}
        observations, rewards, terminations, truncations, infos = self.zoo.step(action_dict)

        self._observations = concatenate(
            self.single_observation_space,
            [observations[agent] for agent in self.zoo.possible_agents],
            self._observations,
        )
        reward_array = np.array([rewards[agent] for agent in self.zoo.possible_agents], dtype=np.float64)
        terminated_array = np.array([terminations[agent] for agent in self.zoo.possible_agents], dtype=np.bool_)
        truncated_array = np.array([truncations[agent] for agent in self.zoo.possible_agents], dtype=np.bool_)

        self._needs_reset = bool(terminated_array.any() or truncated_array.any())
        return np.copy(self._observations), reward_array, terminated_array, truncated_array, {}

    def _ensure_offscreen_renderer(self, width=640, height=480):
        """Lazily build a headless mujoco renderer drawing the whole (shared) team scene."""
        import mujoco

        if self._offscreen is None:
            track = self.zoo.track
            model_xml = '<mujoco><visual><global offheight="%d" offwidth="%d"/></visual></mujoco>' % (height, width)
            mj_model = mujoco.MjModel.from_xml_string(model_xml)
            data = mujoco.MjData(mj_model)
            renderer = mujoco.Renderer(mj_model, height=height, width=width)
            cam = mujoco.MjvCamera()
            opt = mujoco.MjvOption()
            all_points = np.vstack((track.left_points, track.right_points))
            center = all_points.mean(axis=0)
            extent = np.max(np.linalg.norm(all_points - center, axis=1))
            cam.lookat[:] = [center[0], center[1], 0.0]
            cam.distance = 2.0 * extent
            cam.elevation = -90.0
            cam.azimuth = 90.0
            fake_viewer = types.SimpleNamespace(user_scn=renderer.scene, sync=lambda: None)
            self._offscreen = {
                "mj_model": mj_model, "data": data, "renderer": renderer, "cam": cam,
                "opt": opt, "fake_viewer": fake_viewer,
            }
        return self._offscreen

    def render(self):
        import mujoco

        if self.render_mode == "rgb_array":
            off = self._ensure_offscreen_renderer()
            mujoco.mjv_updateScene(
                off["mj_model"], off["data"], off["opt"], None, off["cam"], mujoco.mjtCatBit.mjCAT_ALL, off["renderer"].scene
            )
            self.zoo.render(viewer=off["fake_viewer"])
            return np.ascontiguousarray(off["renderer"].render())

        # "human" (or unset): draw into the zoo's own lazily-opened live viewer.
        self.zoo.render()
        return None

    def close(self):
        if self._offscreen is not None:
            self._offscreen["renderer"].close()
            self._offscreen = None
        self.zoo.close()


def parallel_env(**kwargs):
    return CarsysTrackZooEnv(**kwargs)


def env(**kwargs):
    return parallel_to_aec(parallel_env(**kwargs))


if __name__ == "__main__":
    zoo = parallel_env(num_cars=DEFAULT_NUM_CARS, render_mode="human")
    observations, infos = zoo.reset(seed=0)
    for step_i in range(200):
        actions = {agent: zoo.action_space(agent).sample() for agent in zoo.agents}
        observations, rewards, terminations, truncations, infos = zoo.step(actions)
        zoo.render()
        if not zoo.agents:
            observations, infos = zoo.reset()
    zoo.close()
