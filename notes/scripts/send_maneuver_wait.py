#!/usr/bin/env python3
# send_maneuver.py, but it waits until the car controllers are connected before
# sending the maneuver (same arguments as send_maneuver.py, e.g. --vmax 0.3 --carid 2).
#
# Why: send_maneuver.py publishes the maneuver once, right after start. The
# mbmadctrl controllers (cars 1-3) subscribe with VOLATILE durability, so they
# miss the message if the DDS discovery is not finished at that moment, and the
# car never starts. Car 0 (mbmadcar) subscribes TRANSIENT_LOCAL and always gets it.
# This script does not change send_maneuver.py or any controller.
import sys, os, time
sys.path.insert(0, os.path.expanduser('~/src/mad2/mad_ws/install/mbmadcar/lib/mbmadcar'))
import rclpy
from send_maneuver import SendManeuverNode

TIMEOUT = 30.0  # [s] maximum waiting time for the controllers


def controller_connected(node, carid):
    # the controller of car N is the subscriber node "carctrl" in namespace /mad/carN
    topic = f"/mad/car{carid}/maneuver"
    subs = node.get_subscriptions_info_by_topic(topic)
    found = any(s.node_name == "carctrl" for s in subs)
    # the publisher must also be matched with all subscribers found in the graph
    matched = node.maneuverPubs[carid].get_subscription_count() >= len(subs)
    return found and matched


def main():
  rclpy.init(args=sys.argv)
  node = SendManeuverNode()
  cars = range(4) if node.carid < 0 else [node.carid]
  t0 = time.monotonic()
  missing = list(cars)
  while missing and time.monotonic() - t0 < TIMEOUT:
    rclpy.spin_once(node, timeout_sec=0.1)
    missing = [c for c in cars if not controller_connected(node, c)]
  time.sleep(0.5)  # let the last matching settle
  if missing:
    node.get_logger().warn(f"controllers of cars {missing} not connected after {TIMEOUT:.0f} s, sending anyway")
  else:
    node.get_logger().info(f"all controllers connected after {time.monotonic() - t0:.1f} s, sending maneuver to cars {list(cars)}")
  node.step()
  rclpy.spin(node)
  node.destroy_node()
  rclpy.shutdown()


if __name__ == "__main__":
  main()
