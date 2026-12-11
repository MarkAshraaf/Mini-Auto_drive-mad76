#!/usr/bin/env python3

#
# @brief send_maneuver.py sends maneuver messages to motion contol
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
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from mbmadmsgs.srv import TrackGetWaypoints
from mbmadmsgs.msg import DriveManeuver


class SendManeuverNode(Node):
  def __init__(self):
    super().__init__('send_maneuver')
    carid = 0
    width = 0.35  # 0.35 --> entspricht 4.725cm bzw. 0.04725m
                  # 0.3 --> entspricht 4.05cm bzw. 0.0405m
    vmax = 0.2
    xref = 0.0
    type = DriveManeuver.TYPE_PATHFOLLOW
    alpha = 0.5
    
    if len(sys.argv) > 1:
      carid = int(sys.argv[1])

    # if len(sys.argv) > 2:
    #  width = float(sys.argv[2])

    # register DriveManeuver publisher
    qos = QoSProfile(
      reliability = QoSReliabilityPolicy.RELIABLE,
      #durability = QoSDurabilityPolicy.TRANSIENT_LOCAL,
      history = QoSHistoryPolicy.KEEP_LAST,
      depth=1)
    
    self.inner_curb_Pub = self.create_publisher(DriveManeuver, "/mad/car" + str(carid) + "/inner_curb", qos)
    self.inner_line_Pub = self.create_publisher(DriveManeuver, "/mad/car" + str(carid) + "/inner_line", qos)
    self.outer_curb_Pub = self.create_publisher(DriveManeuver, "/mad/car" + str(carid) + "/outer_curb", qos)
    self.outer_line_Pub = self.create_publisher(DriveManeuver, "/mad/car" + str(carid) + "/outer_line", qos)
    
   
    client = self.create_client(TrackGetWaypoints, '/mad/track/get_waypoints')
    
    while not client.wait_for_service(timeout_sec = 1.0):
      self.get_logger().info('service /mad/track/get_waypoints is not available, waiting again ...')

    self.inner_curb = self.computer_maneuver(client, carid, vmax, 0, type, xref)
    self.inner_line = self.computer_maneuver(client, carid, vmax, width, type, xref)
    self.outer_curb = self.computer_maneuver(client, carid, vmax, 1.0, type, xref)
    self.outer_line = self.computer_maneuver(client, carid, vmax, 1-width, type, xref)
    
    self.timer = self.create_timer(1.0, self.step)
  
  def computer_maneuver(self, client, carid, vmax, alpha, type, xref):
    request = TrackGetWaypoints.Request(
      dx = 0.01,
      alpha = alpha,
      segment_sequence = [ 0 ]
      # segment_sequence = [ 0, 1, 2, 19, 20 ]
      # segmentSequence = [ 11, 12, 13, 14, 15, 16, 17 ] # get path containing sequence of segments
      # segmentSequence = [ 16, 18, 19, 10, 11, 12, 13, 0, 1 ]
    )
    future = client.call_async(request)
    rclpy.spin_until_future_complete(self, future)
    try:
      result = future.result()
    except Exception as e:
      self.get_logger().error('service call failed %r' % (e,))
    else:
      return DriveManeuver(carid = carid,
        breaks = result.breaks,
        segments = result.segments,
        s1 = result.s1,
        s2 = result.s2,
        spline_coefs1 = result.spline_coefs1,
        spline_coefs2 = result.spline_coefs2,
        periodic = True,
        vmax = vmax, # reference speed
        type = type,
        xref = xref, # target parking position
        lapcount = 0
      )
     
      

  def step(self):
      self.inner_curb_Pub.publish(self.inner_curb)
      self.inner_line_Pub.publish(self.inner_line)
      self.outer_curb_Pub.publish(self.outer_curb)
      self.outer_line_Pub.publish(self.outer_line)
      #self.timer.cancel() # stop timer


def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = SendManeuverNode()
  rclpy.spin(node)
  node.destroy_node()
  rclpy.shutdown()

if __name__ == "__main__":
  main()
