#!/usr/bin/env python3

#
# identifies longitudinal speed dynamics
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

import sys
from enum import Enum
import rclpy
from rclpy.clock import Clock
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from std_msgs.msg import Float64MultiArray
import carparameters
import utils
from mbmadmsgs.msg import CarInputs, CarOutputsExtList


# define enum class for states
class State(Enum):
  INIT = 1
  MOVE = 2
  MOVE_OUT_OF_BOUNDS = 3
  STOP = 4
  EXIT = 5

class IdNode(Node):
  def __init__(self):
    super().__init__('id_node')

    # self parameters
    self.p = carparameters.CarParameters()
    BOUNDS = [ [ 0e-3, 0e-3 ], [ 800e-3, 450e-3 ] ]
    OUTER_BOUNDARIES = [ 170e-3 , 30e-3 ]
    self.OUTER_BOUNDS = [ [ BOUNDS[0][0] + OUTER_BOUNDARIES[0], BOUNDS[0][1] + OUTER_BOUNDARIES[1] ], [ BOUNDS[1][0] - OUTER_BOUNDARIES[0], BOUNDS[1][1] - OUTER_BOUNDARIES[1] ] ]
    INNER_BOUNDARIES = [ 200e-3 , 60e-3 ]
    self.INNER_BOUNDS = [ [ BOUNDS[0][0] + INNER_BOUNDARIES[0], BOUNDS[0][1] + INNER_BOUNDARIES[1] ], [ BOUNDS[1][0] - INNER_BOUNDARIES[0], BOUNDS[1][1] - INNER_BOUNDARIES[1] ] ]
    self.PEDALS_MIN = 0.01
    self.PEDALS_MAX = 0.3
    self.PEDALS_STEP = 0.01
    self.TMAX = 5.0
    # path following control
    self.s2ref = 0.2
    self.psiref = 0.0
    TW = 500e-3; # time constant for path following control
    self.KY = self.p.l / (TW*TW)
    self.KSPI = 2.0 * self.p.l / TW

    self.carid = 0
    if len(sys.argv) > 1:
      self.carid = int(sys.argv[1])

    # self states
    self.t = self.now()
    self.t0 = self.t
    self.t1 = 0.0
    self.state = State.INIT
    
    # QOS  
    qos = QoSProfile(
      reliability = QoSReliabilityPolicy.BEST_EFFORT,
      durability = QoSDurabilityPolicy.VOLATILE,
      history = QoSHistoryPolicy.KEEP_LAST,
      depth=1)
    
    # register carinputs publisher
    self.inputsPub = self.create_publisher(CarInputs, "/mad/car" + str(self.carid) + "/carinputs", qos)
    self.inputsMsg = CarInputs(carid = self.carid,
      cmd = CarInputs.CMD_FORWARD,
      pedals = 0.0,
      steering = -0.05)
    
    # register caroutputsext subscriber
    self.outputsSub = self.create_subscription(CarOutputsExtList, "/mad/locate/caroutputsext", self.caroutputsextCallback, qos)
    self.caroutputsextMsg = None

    # register debug publisher
    self.debugPub = self.create_publisher(Float64MultiArray, "/mad/car" + str(self.carid) + "/debug", qos)

        
    # register timer for step
    #self.timer = self.create_timer(self.p.dt, self.step)
      
  def step(self):
    match self.state:
      case State.INIT:
        if self.caroutputsextMsg is not None:
          self.inputsMsg.pedals = self.PEDALS_MIN
          self.t1 = self.t
          self.state = State.MOVE
      case State.MOVE:
        if self.caroutputsextMsg.prob < 1.0:
          print("caroutputsextCallback: prob=", self.caroutputsextMsg.prob)        
        if not self.checkBounds(self.OUTER_BOUNDS) or self.t - self.t1 > self.TMAX:
          self.t1 = self.t
          self.inputsMsg.pedals = -self.inputsMsg.pedals
          self.state = State.MOVE_OUT_OF_BOUNDS
          if self.inputsMsg.pedals >= 0.0:
            self.inputsMsg.pedals = self.inputsMsg.pedals + self.PEDALS_STEP
            if self.inputsMsg.pedals > self.PEDALS_MAX:
              self.inputsMsg.pedals = self.PEDALS_MAX
              self.state = State.STOP            
          print("out of bounds s=", self.caroutputsextMsg.s, " t=", self.t, " pedals=", self.inputsMsg.pedals)
        self.inputsMsg.steering = self.pathControl()
      case State.MOVE_OUT_OF_BOUNDS:
        if self.checkBounds(self.INNER_BOUNDS) or self.t - self.t1 > self.TMAX:
          print("in inner bounds s=", self.caroutputsextMsg.s, " t=", self.t, " pedals=", self.inputsMsg.pedals)
          self.state = State.MOVE
        self.inputsMsg.steering = self.pathControl()
      case State.STOP:
        self.inputsMsg.pedals = 0.0
        self.state = State.EXIT
        self.inputsMsg.steering = self.pathControl()
      case State.EXIT:
        self.state = State.EXIT
    self.inputsPub.publish(self.inputsMsg)
    
    self.t = self.now()
    msg = Float64MultiArray()
    msg.data = [ self.t-self.t0, self.inputsMsg.pedals, self.caroutputsextMsg.v, self.caroutputsextMsg.s[0], self.caroutputsextMsg.s[1], self.caroutputsextMsg.psi ]
    self.debugPub.publish(msg)
    
    #self.t = self.t + self.p.dt
    if self.state == State.EXIT:
      self.destroy_node()
      rclpy.shutdown()

  def caroutputsextCallback(self, msg):
    for m in msg.list:
      if m.carid == self.carid and m.prob > 0.0:
        self.caroutputsextMsg = m
        self.step()

  def checkBounds(self, bounds):
    s = self.caroutputsextMsg.s
    return s[0] >= bounds[0][0] and s[1] >= bounds[0][1] and s[0] <= bounds[1][0] and s[1] <= bounds[1][1]

  def pathControl(self):
    ey = self.caroutputsextMsg.s[1] - self.s2ref
    epsi = utils.subtractAngles(self.caroutputsextMsg.psi, self.psiref)
    speedMin = 0.15
    v = self.caroutputsextMsg.v
    if v >=0.0 and v < speedMin:
      v = speedMin
    elif v < 0.0 and v > -speedMin:
      v = -speedMin    
    delta = (-self.KY * ey / v - self.KSPI * epsi) / v
    delta = delta / self.p.delta_max
    if delta > 1.0:
      delta = 1.0
    if delta < -1.0:
      delta = -1.0
    return delta
  
  def now(self):
    now = Clock().now().to_msg()
    return now.sec + now.nanosec * 1e-9

def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = IdNode()
  rclpy.spin(node)
  node.destroy_node()

if __name__ == "__main__":
  main()
