#!/usr/bin/env python3

#
# @brief send_route.py sends a route to motion planner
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
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from mbmadmsgs.msg import DriveRoute


class SendRouteNode(Node):
  def __init__(self):
    super().__init__('send_maneuver')
    carid = 0
    vmax = 0.5
    xref = 0.0
    
    if len(sys.argv) > 1:
      carid = int(sys.argv[1])

    if len(sys.argv) > 2:
      vmax = float(sys.argv[2])

    if len(sys.argv) > 3:
      xref = float(sys.argv[3])
    
    # register DriveManeuver publisher
    qos = QoSProfile(
      reliability = QoSReliabilityPolicy.RELIABLE,
      durability = QoSDurabilityPolicy.TRANSIENT_LOCAL,
      history = QoSHistoryPolicy.KEEP_LAST,
      depth=1)
    self.routePub = self.create_publisher(DriveRoute, "/mad/car" + str(carid) + "/route", qos)
    self.route = DriveRoute(carid = carid,
      segments = [ 0 ],
      periodic = True, # replans periodically
      vmax = vmax, # reference speed
      xref = xref, # maneuver path arc length
      lapcount = 0)
    self.timer = self.create_timer(1.0, self.step)
      

  def step(self):
      self.routePub.publish(self.route)
      self.timer.cancel() # stop timer


def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = SendRouteNode()
  rclpy.spin(node)
  node.destroy_node()
  rclpy.shutdown()

if __name__ == "__main__":
  main()
