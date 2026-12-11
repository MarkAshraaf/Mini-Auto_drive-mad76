#!/usr/bin/env python3

#
# @brief MAD system simulation (JAX-native car system on the centerline track)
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
JAX-native counterpart to madsystem.py: drives NUM_CARS car systems (defined
in carsys_track_ctrlpathfollow_jax) in parallel with jax.vmap, each following
its own alpha-blended reference path (alpha sampled from [0, 1], see
Track.get_path) from its own randomized initial position/heading. Runs
headless (jax.jit + jax.vmap-compiled, no live mujoco viewer), records the
trajectories, and renders them offline as an MP4 video using MuJoCo's
offscreen renderer (reusing Track.render()/render_spline() and
VehicleDynamics.render() from the live-viewer code path).
"""

import functools
import subprocess
import time
import types

from carparameters import CarParameters as p
from mbmadtrack.track import Track
from mbmadtrack.path_jax import from_scipy_path
from mbmadcar.vehicledynamics import VehicleDynamics
import mbmadcar.carsys_track_ctrlpathfollow_jax as cstcpj
import numpy as np
import jax
import jax.numpy as jnp
import mujoco

TRACK_FILE = "~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml"
NUM_CARS = 100
VMIN = 0.0
VMAX = 0.4
ALPHAMIN = 0.0
ALPHAMAX = 1.0
SIM_DURATION = 20.0  # simulated time to run [ s ]
VIDEO_FILE = "madsystem_jax.mp4"
VIDEO_WIDTH = 800
VIDEO_HEIGHT = 600
SEED = 0


def sample_initial_conditions(track, num_cars, rng):
    """Sample per-car reference-path blend factors and randomized initial states.

    :param track: a loaded mbmadtrack.track.Track.
    :param num_cars: number of cars to sample.
    :param rng: a numpy.random.Generator.
    :return: (alphas, x0) with alphas shape (num_cars,) in [0, 1] and x0 shape
        (num_cars, 4) = [v=0, s1, s2, psi], s1/s2 sampled within the track's
        bounding box and psi sampled from [-pi, pi].
    """
    all_points = np.vstack((track.left_points, track.right_points))
    alphas = rng.uniform(ALPHAMIN, ALPHAMAX, size=num_cars)
    s1 = rng.uniform(all_points[:, 0].min(), all_points[:, 0].max(), size=num_cars)
    s2 = rng.uniform(all_points[:, 1].min(), all_points[:, 1].max(), size=num_cars)
    psi = rng.uniform(-np.pi, np.pi, size=num_cars)
    x0 = np.column_stack((np.zeros(num_cars), s1, s2, psi))
    return alphas, x0


def sample_vref_trajectory(num_cars, num_steps, vmax, dt, change_period=3.0, rng=None):
    """
    Sample a piecewise-constant reference-speed trajectory, independently per car.

    :param num_cars: number of cars (columns).
    :param num_steps: number of simulation steps to cover.
    :param vmax: reference speed is sampled uniformly from [0, vmax].
    :param dt: simulation control-sample period [ s ].
    :param change_period: how often (in seconds) each car's vref is resampled.
    :param rng: a numpy.random.Generator.
    :return: (num_steps, num_cars) array of reference speeds, one row per step.
    """
    steps_per_segment = max(int(round(change_period / dt)), 1)
    num_segments = int(np.ceil(num_steps / steps_per_segment))
    segment_values = rng.uniform(VMIN, VMAX, size=(num_segments, num_cars))
    return np.repeat(segment_values, steps_per_segment, axis=0)[:num_steps]


def simulate(track, num_cars=NUM_CARS, vmax=VMAX, duration=SIM_DURATION, seed=SEED):
    """
    Run num_cars JAX car systems in parallel (jax.vmap) on their own
    alpha-blended reference paths and record their trajectories.

    The whole time loop is a single jax.lax.scan wrapped in one jax.jit, so it
    compiles to one XLA program: a single dispatch runs the complete
    simulation duration on the accelerator, with only one final device->host
    transfer of the recorded trajectory (instead of one dispatch + host sync
    per step, as a plain Python for-loop over batched_step would cause).

    :param track: a loaded mbmadtrack.track.Track (i.e. after load_track()).
    :param num_cars: number of cars to simulate in parallel.
    :param vmax: reference speed is sampled per car from U[0, vmax], resampled every 3 s.
    :param duration: simulated time to run [ s ].
    :param seed: seed for sampling alphas/initial states/reference speeds.
    :return: (t, x, alphas) with t shape (N+1,), x shape (N+1, num_cars, 4)
        = [v, s1, s2, psi] and alphas shape (num_cars,).
    """
    rng = np.random.default_rng(seed)
    alphas, x0 = sample_initial_conditions(track, num_cars, rng)

    paths_jax = [from_scipy_path(track.get_path(alpha=alpha)) for alpha in alphas]
    batched_paths_jax = jax.tree.map(lambda *leaves: jnp.stack(leaves), *paths_jax)
    states = [cstcpj.init_state(x0[i]) for i in range(num_cars)]
    state0 = jax.tree.map(lambda *leaves: jnp.stack(leaves), *states)
    params = cstcpj.init_params()

    num_steps = int(round(duration / p.dt))
    vref_jax = jnp.asarray(sample_vref_trajectory(num_cars, num_steps, vmax, p.dt, rng=rng))

    # vmap over per-car state, vref and path, sharing params/periodic across the batch
    batched_step = jax.vmap(
        functools.partial(cstcpj.step, params=params, periodic=True), in_axes=(0, 0, 0))

    def scan_body(state, vref_t):
        new_state, t = batched_step(state, vref_t, batched_paths_jax)
        return new_state, (new_state.vehicle.x, t)

    @jax.jit
    def rollout(state0, vref_jax):
        _, (x_traj, t_traj) = jax.lax.scan(scan_body, state0, vref_jax)
        return x_traj, t_traj

    x_traj, t_traj = rollout(state0, vref_jax)  # single dispatch; entire duration runs on-device

    x = np.concatenate([np.asarray(state0.vehicle.x)[None, ...], np.asarray(x_traj)], axis=0)
    t = np.concatenate([[0.0], np.asarray(t_traj[:, 0])])  # dt accumulation is identical across cars
    return t, x, alphas


def render_video(track, t, x, alphas, video_file=VIDEO_FILE, width=VIDEO_WIDTH, height=VIDEO_HEIGHT):
    """
    Render the recorded trajectories as an MP4 video using MuJoCo's offscreen
    Renderer. Reuses Track.render()/render_spline() (static curbs + each car's
    own reference path) and VehicleDynamics.render() (car box + velocity
    arrow) exactly as written for the live passive viewer in madsystem.py: both
    only ever touch a `viewer.user_scn`-like MjvScene, so a plain namespace
    exposing the offscreen renderer's own scene as `.user_scn` lets them be
    reused unmodified here.

    :param track: the mbmadtrack.track.Track the trajectories were recorded on.
    :param t: (N+1,) simulated time samples, as returned by simulate().
    :param x: (N+1, num_cars, 4) recorded [v, s1, s2, psi] states, as returned by simulate().
    :param alphas: (num_cars,) reference-path blend factors, as returned by simulate().
    :param video_file: output MP4 path.
    :param width: video frame width in pixels.
    :param height: video frame height in pixels.
    """
    num_cars = x.shape[1]
    colors = [p.boxcolors[i % len(p.boxcolors)] for i in range(num_cars)]
    car_paths = [track.get_path(alpha=alpha) for alpha in alphas]
    vehdyns = [VehicleDynamics(carid=i % len(p.boxcolors)) for i in range(num_cars)]

    model = mujoco.MjModel.from_xml_string(
        f'<mujoco><visual><global offheight="{height}" offwidth="{width}"/></visual></mujoco>')
    data = mujoco.MjData(model)
    renderer = mujoco.Renderer(model, height=height, width=width)
    fake_viewer = types.SimpleNamespace(user_scn=renderer.scene)  # duck-types viewer.user_scn

    all_points = np.vstack((track.left_points, track.right_points))
    center = all_points.mean(axis=0)
    extent = np.max(np.linalg.norm(all_points - center, axis=1))
    cam = mujoco.MjvCamera()
    cam.lookat[:] = [center[0], center[1], 0.0]
    cam.distance = 2.0 * extent
    cam.elevation = -90.0  # top-down view, matching Track.open_viewer()
    cam.azimuth = 90.0
    opt = mujoco.MjvOption()

    ffmpeg = subprocess.Popen([
        "ffmpeg", "-y", "-loglevel", "error",
        "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{width}x{height}", "-r", str(1.0 / p.dt),
        "-i", "-", "-an", "-vcodec", "libx264", "-pix_fmt", "yuv420p", video_file,
    ], stdin=subprocess.PIPE)
    try:
        for k in range(len(t)):
            # mjv_updateScene resets scene.ngeom to 0 (model has no bodies) and
            # positions the top-down camera; static + dynamic geoms are then
            # added fresh into the same scene, exactly as viewer.user_scn is used
            mujoco.mjv_updateScene(model, data, opt, None, cam, mujoco.mjtCatBit.mjCAT_ALL, renderer.scene)
            track.render(fake_viewer)
            # for i in range(num_cars):
            #     track.render_spline(car_paths[i].pp, fake_viewer, color=colors[i])
            for i in range(num_cars):
                vehdyns[i].x = x[k, i, :]
                vehdyns[i].render(fake_viewer)
            ffmpeg.stdin.write(np.ascontiguousarray(renderer.render()).tobytes())
    finally:
        ffmpeg.stdin.close()
        ffmpeg.wait()
        renderer.close()


if __name__ == "__main__":
    track = Track()
    track.load_track(TRACK_FILE)
    # measure wall-clock time for the whole simulation + video rendering
    t0 = time.perf_counter()   
    print(f"{t0-t0:.3f}s Starting simulation ...")
    t, x, alphas = simulate(track)
    t1 = time.perf_counter()
    print(f"{t1-t0:.3f}s Simulated {len(t)} steps ({t[-1]:.2f}s for {x.shape[1]} cars)")
    render_video(track, t, x, alphas)
    t2 = time.perf_counter()
    print(f"{t2-t0:.3f}s Recorded {len(t)} steps ({t[-1]:.2f}s simulated) for {x.shape[1]} cars; "
          f"video written to {VIDEO_FILE}")
