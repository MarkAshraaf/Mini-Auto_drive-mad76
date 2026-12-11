#!/usr/bin/env python3

#
# @brief send_faultinjection.py sends a fault injection message to MAD vision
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
from mbsafemsgs.msg import FaultInjection


def main(args=None):
  if len(sys.argv) > 1:
    fault0 = int(sys.argv[1])
    fault1 = int(sys.argv[2])
  else:
    fault0 = 0
    fault1 = 0

  # create ROS node
  rclpy.init(args=args)
  node0 = rclpy.create_node('send_faultinjection0')
  node1 = rclpy.create_node('send_faultinjection1')
 #  register DriveManeuver publisher
  qos = QoSProfile(depth=1)
  qos.reliability = QoSReliabilityPolicy.RELIABLE

  faultinjectionPub0 = node0.create_publisher(FaultInjection, "/mad/car0/channel0/faultinjection", qos)
  faultinjection0 = FaultInjection(type = fault0)

  faultinjectionPub1 = node1.create_publisher(FaultInjection, "/mad/car0/channel1/faultinjection", qos)
  faultinjection1 = FaultInjection(type = fault1)
  faultinjection0
  faultinjection1
  time.sleep(1)
  faultinjectionPub0.publish(faultinjection0)
  faultinjectionPub1.publish(faultinjection1)
  time.sleep(7)
  node0.destroy_node()
  node1.destroy_node()
  rclpy.shutdown()

if __name__ == "__main__":
  main()

