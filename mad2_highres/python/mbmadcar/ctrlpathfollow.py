#!/usr/bin/env python3


#
# @brief Path following controller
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

from mujoco import viewer
import numpy as np  
import mujoco
from mbctrl.pid import Pid
from mbctrl.smithpredictor import SmithPredictor
from carparameters import CarParameters as p

class PathFollowingController:
    def __init__(self, lookahead=p.Tt, vmin=0.05):
        self.lookahead = lookahead
        self.ky = p.l / (p.Tw_lateral * p.Tw_lateral)
        self.kpsi = 2.0 * p.l / p.Tw_lateral
        self.vmin = vmin
        self.sref = None
        self.deltan = 0.0
        
    def step(self, carx, vref, path):
        """
        Compute the steering control input.
        """
        # closest point on path
        xref = path.get_closest_point(carx[1:3])
        xref += vref * self.lookahead  # Lookahead distance based on reference speed                
        # reference signals
        self.sref, psiref, kapparef = path.pathreference(xref)
        # estimate car state at lookahead time
        xhat = [ vref,
              carx[1] + vref * self.lookahead * np.cos(carx[3]),
              carx[2] + vref * self.lookahead * np.sin(carx[3]),
              carx[3] + vref * self.lookahead * np.tan(self.deltan * p.delta_max / p.deltan_max) / p.l ]             
        # control deviations
        ey, epsi = path.contourerror(xhat, self.sref, psiref)
        # steering angle
        v = vref
        if v > 0.0 and v < self.vmin:
            v = self.vmin
        elif v < 0.0 and v > -self.vmin:
            v = -self.vmin
        deltafb = -(self.ky*ey/v + self.kpsi*epsi) / v
        deltaff = np.arctan(p.l * kapparef)
        delta = deltafb + deltaff
        self.deltan = delta * p.deltan_max / p.delta_max
        if self.deltan > p.deltan_max:
            self.deltan = p.deltan_max
        elif self.deltan < p.deltan_min:
            self.deltan = p.deltan_min
        return self.deltan

    def render(self, viewer=None, scope=None):
        """
        Render reference signals

        :param viewer: The viewer object for rendering
        """
        if viewer is not None and self.sref is not None:
            # plot sref as a red dot
            geom = viewer.user_scn.geoms[viewer.user_scn.ngeom]
            mujoco.mjv_initGeom(
                geom,
                mujoco.mjtGeom.mjGEOM_SPHERE,
                np.array([0.005, 0.0, 0.0]),
                np.array([self.sref[0], self.sref[1], 0.01]),
                np.eye(3).flatten(),
                np.array((1.0, 0.0, 0.0, 1.0), dtype=np.float32),
            )
            geom.emission = 1.0  # self-illuminate: scene has no lights
            viewer.user_scn.ngeom += 1
            viewer.sync()

    
class Controller:
    def __init__(self, lookahead=p.Tt):
        # speed controller: dynamic compensation
        self.vctrl = Pid(kr=p.T / (p.ku*p.Tw_speed), Ti=p.T, Td=0.0, umin=p.un_min, umax=p.un_max,
                         udeadneg=-p.kd0, udeadpos=p.kd0, dt=p.dt)
        self.vsmith = SmithPredictor(d=int(round(p.Tt / p.dt)),
                                     b1=p.ku * (1.0 - np.exp(-p.dt / p.T)), a1=np.exp(-p.dt / p.T))
        self.pathctrl = PathFollowingController(lookahead=lookahead)
        self.un = 0.0
   
    def step(self, x, vref, path):
        """
        Compute the control inputs for the vehicle based on the current state and reference speed.
        """

        # speed control
        e = vref - x[0]        
        unsmith = self.vsmith.step(self.un)
        e -= unsmith
        self.un = self.vctrl.step(e)

        # steering control
        deltan = self.pathctrl.step(x, vref, path)
            
        return self.un, deltan

    def render(self, mode="human", viewer=None, scope=None):
        """
        Render reference signals.

        :param viewer: The viewer object for rendering
        """
        self.pathctrl.render(viewer, scope)