#!/usr/bin/env python3

#
# @brief MAD system simulation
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

import numpy as np
import time
import os
import contextlib
import argparse

from carparameters import CarParameters as p
from mbmadcar.carsys_track_ctrlpathfollow import CarsysTrackCtrlPathFollow, CarsysTrack
from mbmadtrack.track import Track
from mbexperi.scope import Scope

USE_LOCAL_VIEWER = False  # set to False to skip the second (car-frame) curb viewer

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Path following for the MAD76.")
    parser.add_argument("--target-pos", type=float, nargs=3, default=[-1.0, 0.0, 0.0], help="Track car to a target position (cx, cey, cepsi).")
    args = parser.parse_args()
    track = Track()
    track.load_track("~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml")  # Replace with your actual track JSON file path
    path = track.get_path(alpha=0.5)
    othercars = [CarsysTrackCtrlPathFollow(track, x0=[0.0, 0.3, 0.13, np.pi], carid=i+1) for i in range(1)]
    carsys = CarsysTrackCtrlPathFollow(track, x0=[0.0, 0.4, 0.15, np.pi], carid=0, target_pos=args.target_pos)
    cars = [carsys] + othercars
    scope = Scope()
    scope.register_signal("cxd")
    scope.register_signal("posex")
    scope.register_signal("posey")
    scope.register_signal("posepsi")
    scope.register_signal("reward")
    #scope = None
    local_viewer_cm = carsys.open_local_viewer() if USE_LOCAL_VIEWER else contextlib.nullcontext()
    pace = 0.1
    with track.open_viewer() as viewer, local_viewer_cm as local_viewer:
        while viewer.is_running() and (local_viewer is None or local_viewer.is_running()):
            # Static track/spline geoms don't change between steps, so draw them once
            # per outer iteration and only redraw the moving car each step.
            viewer.user_scn.ngeom = 0
            track.render(viewer)
            track.render_line(path.points, viewer)
            vref = 0.4
            pace_tpk1 = time.perf_counter() + np.float64(p.dt) / pace
            base_ngeom = viewer.user_scn.ngeom
            # simulation loop
            while viewer.is_running() and (local_viewer is None or local_viewer.is_running()):
                carsys.step(vref, path, cars=[car.carsys for car in cars])
                viewer.user_scn.ngeom = base_ngeom
                carsys.render("human", viewer, scope)
                carsys.render_local(local_viewer)
                for othercar in othercars:
                    othercar.step(0.0, path)
                    othercar.render("human", viewer)                                
                # Pace stepping to wall-clock time so simulated time tracks real time.
                pace_now = time.perf_counter()
                sleep_time = float(pace_tpk1 - pace_now)
                if sleep_time > 0.0:
                    time.sleep(sleep_time)                
                pace_tpk1 += np.float64(p.dt) / pace
    # os._exit bypasses Python's normal interpreter teardown, which can race with
    # the still-shutting-down GLFW render threads of the two viewers and segfault
    os._exit(0)