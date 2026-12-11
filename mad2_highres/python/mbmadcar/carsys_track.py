#!/usr/bin/env python3

#
# @brief Car system on track with manual control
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

import os
import sys

# mbmadcar's own modules (vehicledynamics, ctrlpathfollow, ...) use bare
# `from carparameters import ...` imports, which only resolve if mbmadcar's own
# directory is on sys.path (true when run as a script, but not e.g. under
# `rl_zoo3.train --gym-packages mbmadcar.carsys_track`); ensure it always is.
_MBMADCAR_DIR = os.path.dirname(os.path.abspath(__file__))
if _MBMADCAR_DIR not in sys.path:
    sys.path.insert(0, _MBMADCAR_DIR)

import types

import numpy as np
import mujoco
import mujoco.viewer
import gymnasium as gym
from gymnasium import spaces

from mbmadcar.vehicledynamics import VehicleDynamics
from mbmadtrack.track import Track
from carparameters import CarParameters as p

DEFAULT_TRACK_FILE = "~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml"

class Obs:
    def __init__(self, delaysteps: int=0):
        self.udelayed = np.zeros((delaysteps, 2), dtype=np.float32)  # FIFO buffer for delayed control inputs
        self.cx = np.float32(-1.0)
        self.cxd = np.float32(0.0)
        self.cs = np.zeros((2, 1), dtype=np.float32)
        self.cpsi = np.float32(0.0)
        self.cey = np.float32(0.0)
        self.cepsi = np.float32(0.0)
        self.ley = np.float32(0.0)
        self.rey = np.float32(0.0)
        self.lsarr = np.zeros((0, 2), dtype=np.float32)
        self.rsarr = np.zeros((0, 2), dtype=np.float32)
        self.posex = np.float32(-p.pos_ex_max)
        self.posey = np.float32(-p.pos_ey_max)
        self.posepsi = np.float32(-p.pos_epsi_max)

class CarsysTrack(gym.Env if gym is not None else object):
    if gym is not None:
        metadata = {"render_modes": ["human", "rgb_array"], "render_fps": 30}

    def __init__(self, vehdyn, track, target_pos=None, numothercars=0, render_mode=None):
        if render_mode is not None and render_mode not in self.metadata["render_modes"]:
            raise ValueError(f"Unsupported render_mode {render_mode!r}, expected one of {self.metadata['render_modes']}")
        self.render_mode = render_mode
        self._viewer = None  # lazily-opened mujoco passive viewer, owned by this env, for "human" mode
        self._offscreen = None  # lazily-built headless renderer state dict for "rgb_array" mode

        self.vehdyn = vehdyn
        self.track = track
        self.obs = Obs(delaysteps=vehdyn.delaysteps)
        self.reward = np.single(0.0)
        self.x0 = np.array(self.vehdyn.x, dtype=np.float32, copy=True)
        self.target_pos = target_pos  # default is race

        self.action_space = spaces.Box(
            low=np.array([p.un_min, p.deltan_min], dtype=np.float32) * p.sac_tanh_factor,
            high=np.array([p.un_max, p.deltan_max], dtype=np.float32) * p.sac_tanh_factor,
            dtype=np.float32,
        )
        numegoobs = 7 if target_pos is not None else 4
        self.observation_space = spaces.Box(
            low=np.float32(-1.0),
            high=np.float32(1.0),
            shape=(p.path_num_next_points*4 + self.vehdyn.delaysteps*2 + numegoobs + numothercars * 4,),
            dtype=np.float32,
        )

    def reset(self, *, seed=None, options=None):
        """Gymnasium-compatible reset method."""
        super().reset(seed=seed)

        if options is not None:
            target_pos = options.get("target_pos", self.target_pos)
            self.target_pos = target_pos  # update target position if provided in options
        elif self.target_pos is not None:  # randomize target position
            # randomize
            self.target_pos = (
                self.np_random.uniform(self.track.center_path.xe - 0.35, self.track.center_path.xe),
                self.np_random.uniform(-0.05, 0.05),
                0.0
            )
            
        # cx = self.np_random.uniform(0.0, self.track.center_path.xe)
        # sref, psiref, kapparef = self.track.center_path.pathreference(cx)
        s1 = self.np_random.uniform(-0.1, 0.9)
        s2 = self.np_random.uniform(-0.05, 0.45)
        psi = self.np_random.uniform(-np.pi, np.pi)
        v = self.np_random.uniform(0.0, p.ku * p.un_max)
        self.vehdyn.reset([v, s1, s2, psi])
        self.obs = Obs(delaysteps=self.vehdyn.delaysteps)
        self.reward = np.float32(0.0)
        self._update_obs()
        return self.get_obs(), {}

    def step(self, action, cars=None):
        """
        Perform a simulation step for the car on the track.

        Gymnasium-style usage: step(action) with action.shape == (2,)
        Legacy usage: step(un, deltan)

        :param action: Gymnasium action array [un, deltan] or motor signal in legacy mode
        :param deltan: Steering signal in legacy mode
        :return: In legacy mode, simulation time after the step. In Gymnasium mode,
                 (obs, reward, terminated, truncated, info).
        """
        action = np.asarray(action, dtype=np.float32)
        
        self._advance_one_step(action)

        obs = self.get_obs(cars=cars)
        terminated = False
        truncated = self.vehdyn.t > 5.0
        info = {}
        return obs, float(self.reward), terminated, truncated, info

    def _advance_one_step(self, action):
        # dynamics
        self.vehdyn.step(action)
        self._update_obs(action)

    def _update_obs(self, action=None):
        if self.vehdyn.delaysteps > 0:
            if action is None:
                self.obs.udelayed.fill(0.0)
            else:
                self.obs.udelayed = np.roll(self.obs.udelayed, -1, axis=0)
                self.obs.udelayed[-1, :] = action
        cxkm1 = self.obs.cx       
        self.obs.cx, self.obs.cs, self.obs.cpsi, _, self.obs.cey, self.obs.cepsi = self.track.center_path.reference_contourerror(self.vehdyn.x)
        self.obs.cxd = np.float32(0.0)
        xe = self.track.center_path.xe
        if cxkm1 > -1.0:
            self.obs.cxd = (((self.obs.cx - cxkm1 + 0.5 * xe) % xe) - 0.5 * xe) / p.dt
        _, _, _, _, self.obs.ley, _ = self.track.left_path.reference_contourerror(self.vehdyn.x)
        _, _, _, _, self.obs.rey, _ = self.track.right_path.reference_contourerror(self.vehdyn.x)
        self.obs.lsarr = self._transform_w2cpolar(self.track.get_next_points(self.obs.cs, self.track.LineType.LEFT))
        self.obs.rsarr = self._transform_w2cpolar(self.track.get_next_points(self.obs.cs, self.track.LineType.RIGHT))

        # default position errors for target position tracking
        self.obs.posex = np.float32(p.pos_ex_min)
        self.obs.posey = np.float32(0.0)
        self.obs.posepsi = np.float32(0.0)

        if self.obs.rey < -p.reward_offtrack_ey_hard or self.obs.ley > p.reward_offtrack_ey_hard:
            self.reward = p.reward_offtrack_hard
        elif self.obs.rey < -p.reward_offtrack_ey_soft or self.obs.ley > p.reward_offtrack_ey_soft:
            self.reward = p.reward_offtrack_soft
        elif np.abs(self.obs.cxd) > p.reward_cxd_max:
            self.reward = p.reward_offtrack_hard
        else:
            self.reward = np.clip(self.obs.cxd / p.reward_cxd_max, -1.0, 1.0)
            # favor forward driving over backward driving, but don't punish backward driving too much
            if self.reward > 0.0 and self.vehdyn.x[0] < -0.05:
                self.reward *= 0.5
            if action is not None:
                self.reward -= (action[0] - self.obs.udelayed[-2, 0]) ** 2 * 0.01  # reward for smooth motor signal
                self.reward -= (action[1] - self.obs.udelayed[-2, 1]) ** 2 * 0.01  # reward for smooth steering signal
            if self.target_pos is not None:
                # reward for driving towards the target position
                # control deviation
                self.obs.posex = np.clip((self.obs.cx - self.target_pos[0] + 0.5 * xe) % xe - 0.5 * xe, p.pos_ex_min, p.pos_ex_max)
                self.obs.posey = np.clip(self.obs.cey - self.target_pos[1], -p.pos_ey_max, p.pos_ey_max)
                self.obs.posepsi = np.clip((self.obs.cepsi - self.target_pos[2] + np.pi) % (2.0 * np.pi) - np.pi, -p.pos_epsi_max, p.pos_epsi_max)
                if 0.9*p.pos_ex_min < self.obs.posex and self.obs.posex < 0.9*p.pos_ex_max:
                    self.reward = ((p.un_max * p.ku) / p.reward_cxd_max + 
                        ((4.0 - np.abs(self.obs.posex) / (-p.pos_ex_min) - 2.0*np.abs(self.obs.posey) / p.pos_ey_max - np.abs(self.obs.posepsi) / p.pos_epsi_max) / 4.0) ** 2
                    )
                

    def get_obs(self, cars=None):
        """
        Get the current observation of the car on the track.

        :return: An array containing the current observation
        """
        # concatenate self.obs.lsarr and self.obs.rsarr to one single 1d array
        if cars is None:
            other_obs = np.zeros(0, dtype=np.float32)
        else:
            # add other cars' positions to the observation
            other_obs = np.zeros((len(cars)-1) * 4, dtype=np.float32)
            i = 0
            for car in cars:
                if car is not self:                    
                    dist, angle = self._transform_w2cpolar(car.vehdyn.x[1:3])
                    other_obs[i*4:(i+1)*4] = np.array([car.vehdyn.x[0] / (p.un_max * p.ku),
                                                    dist / p.dist_other_max, 
                                                    angle / np.pi,
                                                    ((car.vehdyn.x[3] - self.vehdyn.x[3] + np.pi) % (2.0 * np.pi) - np.pi) / np.pi], dtype=np.float32)
                    i += 1
        if self.target_pos is None:
            obs = np.clip(np.concatenate([
                            self.obs.udelayed.flatten(),
                            self.obs.lsarr.flatten(),
                            self.obs.rsarr.flatten(),
                            np.array([self.vehdyn.x[0] / (p.un_max * p.ku),
                                      self.obs.cxd / p.reward_cxd_max,
                                      self.obs.cey,
                                      self.obs.cepsi / np.pi], 
                                    dtype=np.float32),
                            other_obs
                        ]), -1.0, 1.0)
        else:
            obs = np.clip(np.concatenate([
                self.obs.udelayed.flatten(),
                self.obs.lsarr.flatten(),
                self.obs.rsarr.flatten(),
                np.array([self.vehdyn.x[0] / (p.un_max * p.ku),
                          self.obs.cxd / p.reward_cxd_max,
                          self.obs.cey,
                          self.obs.cepsi / np.pi,
                          self.obs.posex / (-p.pos_ex_min),
                          self.obs.posey / p.pos_ey_max,
                          self.obs.posepsi / p.pos_epsi_max],                           
                        dtype=np.float32),
                other_obs
                ]), -1.0, 1.0)
        return obs

    def get_reward(self):
        """
        Compute the reward based on the current observation.

        :return: Reward value
        """        
        return self.reward
        
    def _transform_w2c(self, sw):
        """
        Transform one or more points from world coordinates to car coordinates.

        :param sw: Point(s) in world coordinates, shape (2,) or (N, 2)
        :return: Point(s) in car coordinates, same shape as sw
        """
        d = np.asarray(sw) - self.vehdyn.x[1:3]
        cphi = np.cos(self.vehdyn.x[3])
        sphi = np.sin(self.vehdyn.x[3])
        rot_w2c = np.array([[cphi, sphi], [-sphi, cphi]])  # R(phi)^T: world-to-car rotation
        return d @ rot_w2c.T

    def _transform_w2cpolar(self, sw):
        """
        Transform one or more points from world coordinates to polar car coordinates.

        :param sw: Point(s) in world coordinates, shape (2,) or (N, 2)
        :return: Point(s) in polar car coordinates
        """
        d = np.asarray(sw) - self.vehdyn.x[1:3]
        angles = np.arctan2(d[..., 1], d[..., 0]) - self.vehdyn.x[3]
        angles = (angles + np.pi) % (2.0 * np.pi) - np.pi  # wrap to [-pi, pi]
        distances = np.linalg.norm(d, axis=-1)
        return np.stack((distances, angles), axis=-1)
        
    def _transform_f2w(self, sf):
        """
        Transform one or more points from Fresnel coordinates to world coordinates.

        :param sf: Point(s) in Fresnel coordinates, shape (3,) or (N, 3)
        :return: Point(s) in world coordinates, same shape as sf
        """
        return self.track.center_path.transform_f2w(sf)
        
    
    def render(self, mode=None, viewer=None, scope=None):
        """
        Render the car system on the track.

        Gymnasium-compatible usage: call with no arguments; the mode is taken from
        ``self.render_mode`` (set at construction). ``"human"`` opens/reuses a live
        mujoco passive viewer (returns None); ``"rgb_array"`` draws into a headless
        offscreen renderer and returns an (H, W, 3) uint8 frame, e.g. for
        ``gymnasium.wrappers.RecordVideo``.

        Legacy usage: pass an already-open ``viewer`` explicitly (as done by
        madsystem_sb3.py/madsystem_masac.py, which manage the scene/track drawing
        themselves) to just draw this car's geoms/markers into it.

        :param mode: Render mode override; defaults to self.render_mode if omitted.
        :param viewer: An already-open mujoco viewer/scene to draw into (legacy mode).
        :param scope: Optional scope object to log signals to.
        """
        if scope is not None:
            # measure x
            scope.add_data("cxd", self.obs.cxd, self.vehdyn.t)
            scope.add_data("posex", self.obs.posex, self.vehdyn.t)
            scope.add_data("posey", self.obs.posey, self.vehdyn.t)
            scope.add_data("posepsi", self.obs.posepsi, self.vehdyn.t)
            scope.add_data("reward", self.reward, self.vehdyn.t)

        if viewer is not None:
            # legacy path: caller owns the scene (clearing ngeom / drawing the track)
            self._draw_car_and_markers(viewer)
            viewer.sync()
            return None

        mode = mode if mode is not None else self.render_mode
        if mode is None:
            return None
        if mode == "human":
            v = self._ensure_human_viewer()
            v.user_scn.ngeom = 0
            self.track.render(v)
            self._draw_car_and_markers(v)
            v.sync()
            return None
        if mode == "rgb_array":
            return self._render_rgb_array()
        raise ValueError(f"Unsupported render mode: {mode!r}")

    def _draw_car_and_markers(self, viewer):
        """Draw this car's box/velocity vector plus the contour-error/target markers."""
        self.vehdyn.render(viewer)
        # plot sref as a red dot
        centergeom = viewer.user_scn.geoms[viewer.user_scn.ngeom]
        mujoco.mjv_initGeom(
            centergeom,
            mujoco.mjtGeom.mjGEOM_SPHERE,
            np.array([0.005, 0.0, 0.0]),
            np.array([self.obs.cs[0], self.obs.cs[1], 0.01]),
            np.eye(3).flatten(),
            np.array(p.boxcolors[self.vehdyn.carid], dtype=np.float32),
        )
        centergeom.emission = 1.0  # self-illuminate: scene has no lights
        viewer.user_scn.ngeom += 1
        if self.target_pos is not None:
            # plot target position as a yellow dot
            targetgeom = viewer.user_scn.geoms[viewer.user_scn.ngeom]
            targetpos = self._transform_f2w(np.array(self.target_pos, dtype=np.float32))
            targetpos[2] = 0.01  # slightly above ground to avoid z-fighting
            mujoco.mjv_initGeom(
                targetgeom,
                mujoco.mjtGeom.mjGEOM_SPHERE,
                np.array([0.005, 0.0, 0.0]),
                targetpos,
                np.eye(3).flatten(),
                np.array((1.0, 1.0, 0.0, 1.0), dtype=np.float32),
            )
            targetgeom.emission = 1.0  # self-illuminate: scene has no lights
            viewer.user_scn.ngeom += 1

    def _ensure_human_viewer(self):
        """Lazily open (once) the mujoco passive viewer used for self-managed "human" rendering."""
        if self._viewer is None:
            self._viewer = self.track.open_viewer()
        return self._viewer

    def _ensure_offscreen_renderer(self, width=640, height=480):
        """Lazily build (once) the headless mujoco.Renderer used for "rgb_array" rendering."""
        if self._offscreen is None:
            model_xml = '<mujoco><visual><global offheight="%d" offwidth="%d"/></visual></mujoco>' % (height, width)
            mj_model = mujoco.MjModel.from_xml_string(model_xml)
            data = mujoco.MjData(mj_model)
            renderer = mujoco.Renderer(mj_model, height=height, width=width)
            cam = mujoco.MjvCamera()
            opt = mujoco.MjvOption()
            all_points = np.vstack((self.track.left_points, self.track.right_points))
            center = all_points.mean(axis=0)
            extent = np.max(np.linalg.norm(all_points - center, axis=1))
            cam.lookat[:] = [center[0], center[1], 0.0]
            cam.distance = 2.0 * extent
            cam.elevation = -90.0  # top-down view
            cam.azimuth = 90.0
            fake_viewer = types.SimpleNamespace(user_scn=renderer.scene, sync=lambda: None)
            self._offscreen = {
                "mj_model": mj_model,
                "data": data,
                "renderer": renderer,
                "cam": cam,
                "opt": opt,
                "fake_viewer": fake_viewer,
            }
        return self._offscreen

    def _render_rgb_array(self):
        off = self._ensure_offscreen_renderer()
        renderer, cam, opt = off["renderer"], off["cam"], off["opt"]
        fake_viewer = off["fake_viewer"]
        mujoco.mjv_updateScene(off["mj_model"], off["data"], opt, None, cam, mujoco.mjtCatBit.mjCAT_ALL, renderer.scene)
        renderer.scene.ngeom = 0
        self.track.render(fake_viewer)
        self._draw_car_and_markers(fake_viewer)
        return np.ascontiguousarray(renderer.render())

    def close(self):
        """Gymnasium-compatible cleanup hook; releases any self-managed viewer/renderer."""
        if self._viewer is not None:
            try:
                self._viewer.close()
            except Exception:
                pass
            self._viewer = None
        if self._offscreen is not None:
            try:
                self._offscreen["renderer"].close()
            except Exception:
                pass
            self._offscreen = None
        return None

    def open_local_viewer(self, extent=0.3):
        """Launch a second mujoco passive viewer for the car-relative (car-frame) curb view."""
        model = mujoco.MjModel.from_xml_string('<mujoco/>')
        data = mujoco.MjData(model)
        viewer = mujoco.viewer.launch_passive(model, data)
        viewer.cam.lookat[:] = [0.0, 0.0, 0.0]
        viewer.cam.distance = 2.0 * extent
        viewer.cam.elevation = -90.0  # look straight down for a 2D top-down view
        viewer.cam.azimuth = 90.0
        return viewer

    def render_local(self, viewer=None):
        """
        Render the upcoming left/right curb points (obs.left_curb/right_curb, in
        car-relative coordinates) into a separate local viewer, e.g. as opened
        by open_local_viewer().

        :param viewer: An already-open mujoco passive viewer for the local view.
        """
        if viewer is None:
            return
        viewer.user_scn.ngeom = 0
        self.track.render_line(self.obs.lsarr, viewer, color=[0.0, 1.0, 0.0, 1.0])
        self.track.render_line(self.obs.rsarr, viewer, color=[1.0, 0.0, 0.0, 1.0])
        viewer.sync()


def load_track(track_file: str | None = None) -> Track:
    """Load a Track from a YAML file, defaulting to the MAD vision-ArUco track."""
    if track_file is None:
        track_file = DEFAULT_TRACK_FILE
    track_file = os.path.expanduser(track_file)
    if not os.path.exists(track_file):
        raise FileNotFoundError(f"Track file not found: {track_file}")
    track = Track()
    track.load_track(track_file)
    return track


class CarsysTrackEnv(CarsysTrack):
    """
    Gymnasium entry point for CarsysTrack that gym.make()/rl_zoo3 can instantiate
    from plain constructor kwargs (track_file/x0/...) instead of pre-built
    VehicleDynamics/Track objects.
    """

    def __init__(self, 
                 track_file: str | None = None, target_pos: tuple[float, float] | None = None, x0=None, carid: int = 0, delaysteps: int | None = None,
                 numothercars: int = 0, render_mode: str | None = None):
        if x0 is None:
            x0 = [0.0, 0.4, 0.15, np.pi]
        if delaysteps is None:
            delaysteps = int(round(p.Tt / p.dt))
        track = load_track(track_file)
        vehdyn = VehicleDynamics(x0=x0, carid=carid, delaysteps=delaysteps)
        super().__init__(vehdyn, track, target_pos=target_pos, numothercars=numothercars, render_mode=render_mode)


# Register with Gymnasium so gym.make("CarsysTrack-v0") / rl_zoo3 --gym-packages work.
if gym is not None and "CarsysTrack-v0" not in gym.envs.registry:
    gym.register(id="CarsysTrack-v0", entry_point="mbmadcar.carsys_track:CarsysTrackEnv")


