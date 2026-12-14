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
import time
import argparse
import rclpy
import numpy as np
from scipy.interpolate import CubicSpline
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from mbmadmsgs.srv import TrackGetWaypoints
from mbmadmsgs.msg import DriveManeuver

DX = 0.01 # sampling step size
TRACK_SIZE = np.array([ 0.8, 0.45 ]) # track size in s1 and s2 direction
KAPPA_DEFAULT = 1e9
BOUNDARY = 0.04 # boundary for circular arcs [m]
CTRL_TIMEOUT = 30.0 # maximum waiting time for the car controllers [s]

def int_in_range(name, min_value, max_value):
  def _validator(value):
    ivalue = int(value)
    if ivalue < min_value or ivalue > max_value:
      raise argparse.ArgumentTypeError(
        f'{name} must be in [{min_value}, {max_value}] (got {ivalue})')
    return ivalue
  return _validator

class SendManeuverNode(Node):
  def __init__(self):
    super().__init__('send_maneuver')
    
    parser = argparse.ArgumentParser()
    parser.add_argument('--carid', type=int_in_range('carid', -1, 3), default=-1)
    parser.add_argument('--vmax', type=float, default=0.3)
    parser.add_argument('--alpha', type=float, default=-1.0)
    parser.add_argument('--xref', type=float, default=0.0)
    parser.add_argument('--kappamin', type=float, default=-KAPPA_DEFAULT)
    parser.add_argument('--kappamax', type=float, default=KAPPA_DEFAULT)
    parser.add_argument('--deltapwm', type=float, default=0.0)
    parser.add_argument('--plot', type=bool, default=False)
    args = parser.parse_args()

    if args.kappamin > args.kappamax:
      parser.error(f'kappamin ({args.kappamin}) must be <= kappamax ({args.kappamax})')

    self.carid = args.carid
    self.plot = args.plot
    vmax = args.vmax
    alpha = args.alpha
    xref = args.xref
    self.kappamin = args.kappamin
    self.kappamax = args.kappamax
    self.deltapwm = args.deltapwm
    self.kappa = KAPPA_DEFAULT
    if self.kappamin > -KAPPA_DEFAULT:
      self.kappa = self.kappamin
    
    type = DriveManeuver.TYPE_PATHFOLLOW
    if xref != 0.0:
      type = DriveManeuver.TYPE_PARK

    # register DriveManeuver publisher
    qos = QoSProfile(
      reliability = QoSReliabilityPolicy.RELIABLE,
      durability = QoSDurabilityPolicy.TRANSIENT_LOCAL,
      history = QoSHistoryPolicy.KEEP_LAST,
      depth=1)
    self.maneuverPubs = []
    self.maneuverpassPubs = []
    for carid in range(4):
      self.maneuverPubs.append(
        self.create_publisher(DriveManeuver, f"/mad/car{carid}/maneuver", qos)
      )
      self.maneuverpassPubs.append(
        self.create_publisher(DriveManeuver, f"/mad/car{carid}/maneuverpass", qos)
      )
    client = self.create_client(TrackGetWaypoints, '/mad/get_waypoints')
    while not client.wait_for_service(timeout_sec = 1.0):
      self.get_logger().info('service /mad/get_waypoints is not available, waiting again ...')
    if self.kappa < KAPPA_DEFAULT:
      self.maneuver = self.compute_circle_maneuver(self.carid, vmax, self.kappa, type, xref)
      self.maneuverpass = None
    else:
      self.maneuver = self.compute_maneuver(client, self.carid, vmax, alpha, type, xref)
      self.maneuverpass = self.compute_maneuver(client, self.carid, vmax, 0.8, type, xref)
    
  def compute_circle_maneuver(self, carid, vmax, kappa, type, xref):
    self.center = TRACK_SIZE * 0.5            
    if np.abs(kappa) > 1e-9: # circular arc
      radius = 1.0 / np.abs(kappa)
      xe = 2.0 * np.pi * radius
      x = np.linspace(0.0, xe, num=int(xe / DX))
      angles = x * kappa
      s = self.center + radius * np.column_stack((np.cos(angles), np.sin(angles)))
      if kappa > 0.0:
        s2min = np.min(s[:,1])
        if s2min < BOUNDARY: # radius is too large in vertical direction
          if radius > TRACK_SIZE[0] * 0.5: # radius is also too large in horizontal direction
            s[:,1] += (np.sqrt(radius**2 - (TRACK_SIZE[0] * 0.5)**2) + radius) * 0.5
          else:          
            s[:,1] += (BOUNDARY - s2min)
      else:
        s2max = np.max(s[:,1])
        if s2max > TRACK_SIZE[1] - BOUNDARY:  # radius is too large in vertical direction
          if radius > TRACK_SIZE[0] * 0.5: # radius is also too large in horizontal direction
            s[:,1] -= (np.sqrt(radius**2 - (TRACK_SIZE[0] * 0.5)**2) + radius) * 0.5
          else:          
            s[:,1] -= (BOUNDARY +s2max - TRACK_SIZE[1])
      pp = CubicSpline(x, s, bc_type='periodic')
      periodic = True      
    else: # straight line
      x = np.linspace(0.0, TRACK_SIZE[0], num=int(TRACK_SIZE[0] / DX))
      s = np.column_stack((x, np.full_like(x, self.center[1])))
      pp = CubicSpline(x, s, bc_type='natural')
      periodic = False
      
    spline_coefs1 = pp.c[:,:,0].reshape(-1, order='F').tolist()
    spline_coefs2 = pp.c[:,:,1].reshape(-1, order='F').tolist()
    return DriveManeuver(carid = carid,
      breaks = x.tolist(),
      segments = [],
      s1 = s[:,0].tolist(),
      s2 = s[:,1].tolist(),
      spline_coefs1 = spline_coefs1,
      spline_coefs2 = spline_coefs2,
      periodic = periodic,
      vmax = vmax, # reference speed
      type = type,
      xref = xref, # target parking position
      lapcount = 0
    )

  def compute_maneuver(self, client, carid, vmax, alpha, type, xref):
    request = TrackGetWaypoints.Request(
      dx = DX,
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

  def controller_connected(self, carid):
    # the controller of car N is the subscriber node "carctrl" of /mad/carN/maneuver
    subs = self.get_subscriptions_info_by_topic(f"/mad/car{carid}/maneuver")
    found = any(s.node_name == 'carctrl' for s in subs)
    # the publisher must also be matched with all subscribers
    matched = self.maneuverPubs[carid].get_subscription_count() >= len(subs)
    return found and matched

  def wait_for_controllers(self, timeout = CTRL_TIMEOUT):
    # The maneuver is published only once. The mbmadctrl controllers subscribe with
    # VOLATILE durability and miss it if they are not connected yet at that moment
    # (the car then never starts). Therefore wait for the controllers first.
    cars = list(range(4)) if self.carid < 0 else [self.carid]
    self.get_logger().info(f'waiting for the controllers of cars {cars} ...')
    t0 = time.monotonic()
    missing = cars
    while missing and time.monotonic() - t0 < timeout:
      rclpy.spin_once(self, timeout_sec=0.1)
      missing = [c for c in cars if not self.controller_connected(c)]
    time.sleep(0.5) # let the last connection settle
    if missing:
      self.get_logger().warn(f'controllers of cars {missing} not connected after {timeout:.0f} s, sending anyway')
    else:
      self.get_logger().info(f'all controllers connected after {time.monotonic() - t0:.1f} s, sending maneuver to cars {cars}')

  def step(self):
      if self.carid < 0:
        for carid in range(0,4):
          self.maneuver.carid = carid
          self.maneuverPubs[carid].publish(self.maneuver)
          if self.maneuverpass is not None:
            self.maneuverpass.carid = carid
            self.maneuverpassPubs[carid].publish(self.maneuverpass)
      else:
        self.maneuverPubs[self.carid].publish(self.maneuver)
        if self.maneuverpass is not None:
          self.maneuverpassPubs[self.carid].publish(self.maneuverpass)
      #self.timer.cancel() # stop timer


def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = SendManeuverNode()
  node.wait_for_controllers()
  node.step()
  rclpy.spin(node)
  node.destroy_node()
  rclpy.shutdown()

if __name__ == "__main__":
  main()
