#!/usr/bin/env python3

#
# @brief id_maneuver.py uses send_maneuver.py to identify vehicle dynamics
#    
# Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
#  
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms 
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
# See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

import sys
import time
import rclpy
import numpy as np
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from send_maneuver import SendManeuverNode, TRACK_SIZE
from mbmadmsgs.msg import CarObsList, CarInputs
from idlateral import IdLateral
from carparameters import CarParameters
from mbmadmsgs.msg import DriveManeuver

TRACK_S1MAX = 0.7
TRACK_S1MIN = 0.1
TRACK_S2MAX = 0.4
TRACK_S2MIN = 0.05
TRACK_S2CENTER = TRACK_SIZE[1] * 0.5
KAPPASTEP = 1.0

class IdManeuverNode(SendManeuverNode):
  def __init__(self): 
    super().__init__()
    # self parameters
    self.p = CarParameters()
    # estimator
    self.id = IdLateral()
    # ROS
    qos = QoSProfile(
      reliability = QoSReliabilityPolicy.BEST_EFFORT,
      durability = QoSDurabilityPolicy.VOLATILE,
      history = QoSHistoryPolicy.KEEP_LAST,
      depth=1)
    self.carObsSub = self.create_subscription(CarObsList, '/mad/locate/carobs', self.car_obs_callback, qos)
    self.carInputs = self.create_subscription(CarInputs, f'/mad/car{self.carid}/carinputs', self.car_inputs_callback, qos)
    # data
    self.d = np.empty((0, 7)) # [t, s1, s2, psi, v, un, deltan]
    self.t = 0.0
    self.carinputsmsg = None
    print("kappa\tvmax\tr\tdelta\tdeltan\tEG\tresiduals")
    
  def car_obs_callback(self, msg):
    # Process the received car observation messages
    self.t = self.t + self.p.dt
    if len(msg.list) > self.carid:
      carobs = msg.list[self.carid]
      if carobs.prob > 0.9 and np.abs(self.maneuver.vmax - carobs.v) < 0.5 * np.abs(self.maneuver.vmax): # setpoint in speed reached
        if self.carinputsmsg is not None:
          self.d = np.vstack([self.d, [self.t, carobs.s[0], carobs.s[1], carobs.psi, carobs.v, self.carinputsmsg.pedals, self.carinputsmsg.steering]])
        if np.abs(self.kappa) > 0.0:          
          track_s2max = min(TRACK_S2MAX, TRACK_S2CENTER + 0.8 / np.abs(self.kappa))
          track_s2min = max(TRACK_S2MIN, TRACK_S2CENTER - 0.8 / np.abs(self.kappa))
        else:
          track_s2max = TRACK_S2MAX
          track_s2min = TRACK_S2MIN
        if self.maneuver.vmax > 0.0: # forward driving
          if (carobs.s[0] > TRACK_S1MAX
            or (self.kappa > 0.0 and carobs.s[1] > track_s2max and carobs.s[0] > self.center[0])
            or (self.kappa < 0.0 and carobs.s[1] < track_s2min and carobs.s[0] > self.center[0])):
            if self.d.shape[0] > 0:
              r, delta, deltan, EG, residuals = self.id.idRadius(self.d, self.kappa, self.maneuver.vmax, plot=self.plot)
              if self.kappa > self.kappamin: # remove first measurement because car is off-track
                print(f"{self.kappa}\t{self.maneuver.vmax}\t{r}\t{delta}\t{deltan}\t{EG}\t{residuals[0]}")
              self.d = np.empty((0, 7))
              self.t = 0.0
              if self.kappa < self.kappamax:
                self.kappa = self.kappa + KAPPASTEP
                if self.kappa > self.kappamax:
                  self.kappa = self.kappamax                
            self.maneuver = self.compute_circle_maneuver(self.carid, -np.abs(self.maneuver.vmax), self.kappa, DriveManeuver.TYPE_PATHFOLLOW, 0.0)    
            self.step()           
        else: # backward driving
          if (carobs.s[0] < TRACK_S1MIN
            or (self.kappa > 0.0 and carobs.s[1] > track_s2max and carobs.s[0] < self.center[0])
            or (self.kappa < 0.0 and carobs.s[1] < track_s2min and carobs.s[0] < self.center[0])):
            if self.d.shape[0] > 0:
              r, delta, deltan, EG, residuals = self.id.idRadius(self.d, self.kappa, self.maneuver.vmax, plot=self.plot)
              print(f"{self.kappa}\t{self.maneuver.vmax}\t{r}\t{delta}\t{deltan}\t{EG}\t{residuals[0]}")
              self.d = np.empty((0, 7))
              self.t = 0.7
            self.maneuver = self.compute_circle_maneuver(self.carid, np.abs(self.maneuver.vmax), self.kappa, DriveManeuver.TYPE_PATHFOLLOW, 0.0)
            self.step()          

  def car_inputs_callback(self, msg):
    # Process the received car input messages
    if msg.carid == self.carid:
      self.carinputsmsg = msg
  
def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = IdManeuverNode()
  node.step()
  rclpy.spin(node)
  node.destroy_node()
  rclpy.shutdown()

if __name__ == "__main__":
  main()
