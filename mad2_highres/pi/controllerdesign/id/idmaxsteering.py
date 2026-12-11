#!/usr/bin/env python3

#
# identifies maximum steering angle
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

import sys
from enum import Enum
import numpy as np
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
import carparameters
import utils
from mbmadmsgs.msg import CarInputs, CarOutputsList


# define enum class for states
class State(Enum):
  INIT = 1
  MOVE_TO_START = 2
  MOVE_TO_STOP = 3
  EXIT = 4

class IdNode(Node):
  def __init__(self):
    super().__init__('id_node')

    # self parameters
    self.p = carparameters.CarParameters()
    self.psiStart = 0.0 # start angle
    self.psiStop = np.pi # stop angle

    self.carid = 0
    self.pedals = 0.1
    self.steering = 1.0
    if len(sys.argv) > 1:
      self.carid = int(sys.argv[1])

    if len(sys.argv) > 2:
      self.pedals = float(sys.argv[2])

    if len(sys.argv) > 3:
      self.steering = float(sys.argv[3])

    # self states
    self.t = 0.0    
    self.state = State.INIT
    self.psikm1 = 0.0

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
      steering = 0.0)
    
    # register caroutputs subscriber
    self.outputsSub = self.create_subscription(CarOutputsList, "/mad/vision/caroutputs", self.caroutputsCallback, qos)
    self.caroutputsMsg = None
        
    # register timer for step
    #self.timer = self.create_timer(self.p.dt, self.step)
      
  def step(self):
    match self.state:
      case State.INIT:
        if self.caroutputsMsg is not None:
          self.inputsMsg.steering = self.steering
          self.inputsMsg.pedals = self.pedals
          #print("new state: MOVE_TO_START")
          self.state = State.MOVE_TO_START
      case State.MOVE_TO_START:
        if self.checkPsiReached(self.psiStart):
          self.sStart = self.caroutputsMsg.s
          #print("sStart=", self.sStart)
          self.inputsMsg.steering = self.steering
          self.inputsMsg.pedals = self.pedals
          #print("new state: MOVE_TO_STOP")
          self.state = State.MOVE_TO_STOP
      case State.MOVE_TO_STOP:
        if self.checkPsiReached(self.psiStop):
          self.sStop = self.caroutputsMsg.s
          ds = self.sStop - self.sStart
          r = 0.5 * np.sqrt(ds[0] ** 2 + ds[1] ** 2)
          delta = np.arctan(self.p.l / r) * 180.0 / np.pi
          print("r=", r, " delta=", delta, " delta/steering=", delta / self.steering)
          self.inputsMsg.steering = self.steering 
          self.inputsMsg.pedals = 0.0
          #print("new state: EXIT")
          self.state = State.EXIT
      case State.EXIT:
        self.state = State.EXIT
    self.inputsPub.publish(self.inputsMsg)
    if self.caroutputsMsg is not None:
          self.psikm1 = self.caroutputsMsg.psi
    self.t = self.t + self.p.dt
    if self.state == State.EXIT:      
      self.destroy_node()
      rclpy.shutdown()

  def caroutputsCallback(self, msg):
    for m in msg.list:
      if m.carid == self.carid:
        self.caroutputsMsg = m
        self.step()

  def checkPsiReached(self, psiRef):
    dpsikm1= utils.subtractAngles(self.psikm1, psiRef)
    dpsi= utils.subtractAngles(self.caroutputsMsg.psi, psiRef)
    #print("dpsikm1=", dpsikm1, " dpsi=", dpsi)
    return (self.steering >= 0.0 and dpsikm1 < 0.0 and dpsikm1 > -np.pi*0.5 and dpsi >= 0.0 and dpsi < np.pi*0.5) or (self.steering < 0.0
      and dpsikm1 > 0.0 and dpsikm1 < np.pi*0.5 and dpsi <= 0.0 and dpsi > -np.pi*0.5)

def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = IdNode()
  rclpy.spin(node)
  node.destroy_node()

if __name__ == "__main__":
  main()
