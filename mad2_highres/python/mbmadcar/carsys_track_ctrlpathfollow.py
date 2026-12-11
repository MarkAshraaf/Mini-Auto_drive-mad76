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

from mbmadcar.carsys_track import CarsysTrack
from mbmadcar.ctrlpathfollow import Controller
from mbmadcar.vehicledynamics import VehicleDynamics

class CarsysTrackCtrlPathFollow:
    """
    Car system on track with path following control.
    """
    def __init__(self, track, x0=[0.0, 0.0, 0.0, 0.0], carid=0, target_pos=None):
        self.carsys = CarsysTrack(VehicleDynamics(x0=x0, carid=carid), track, target_pos=target_pos)
        self.ctrl = Controller()
        
    def step(self, vref, path, cars=None):
        """
        Perform a simulation step for the car on the track.

        :param vref: Reference speed for the path following controller
        :param path: Path information for the path following controller
        :return: Simulation time after the step
        """
        un, deltan = self.ctrl.step(self.carsys.vehdyn.x, vref, path)
        return self.carsys.step([un, deltan], cars=cars)

    def render(self, mode="human", viewer=None, scope=None):
        """
        Render the car system on the track.
        
        :param mode: Rendering mode (default: "human")
        :param viewer: The viewer object for rendering
        :param scope: The scope object for rendering
        """
        self.carsys.render(mode, viewer, scope)
        self.ctrl.render(mode, viewer, scope)

    def open_local_viewer(self, extent=0.3):
        """Launch a second mujoco passive viewer for the car-relative (car-frame) curb view."""
        return self.carsys.open_local_viewer(extent)

    def render_local(self, viewer=None):
        """
        Render the upcoming left/right curb points (car-relative coordinates)
        into a separate local viewer, as opened by open_local_viewer().

        :param viewer: An already-open mujoco passive viewer for the local view.
        """
        self.carsys.render_local(viewer)

        