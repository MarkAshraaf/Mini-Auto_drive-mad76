#!/usr/bin/env python3

#
# ROS2 node to identify radius, steering angle, v, beta, EG, cr, cf
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

import sys
from enum import Enum
import numpy as np
import matplotlib.pyplot as plt
import rclpy
from rclpy.node import Node
from rclpy.qos import QoSDurabilityPolicy, QoSHistoryPolicy, QoSReliabilityPolicy
from rclpy.qos import QoSProfile
from mbmadmsgs.msg import CarInputs, CarOutputsList
from carparameters import CarParameters
import utils
from idlateral import IdLateral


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
    self.p = CarParameters()

    # estimator
    self.id = IdLateral()

    # parameters
    self.csvfilename = "idlateral.csv"
    self.carid = 0
    self.pedals = 0.07
    self.steering = 0.93
    self.pulse_steering = 0.0
    self.pulse_dutycycle = 0.2
    self.pulse_period = 1.0
    self.lapsmax = 3
    self.idsteering = 1
    if len(sys.argv) > 1:
      self.carid = int(sys.argv[1])

    if len(sys.argv) > 2:
      self.pedals = float(sys.argv[2])

    if len(sys.argv) > 3:
      self.steering = float(sys.argv[3])

    if len(sys.argv) > 4:
      self.lapsmax = int(sys.argv[4])

    if len(sys.argv) > 5:
      self.idsteering = int(sys.argv[5])

    # self states
    self.t = 0.0
    self.state = State.INIT
    self.psikm1 = 0.0
    self.lap = 0

    # empty numpy array
    self.d = np.empty((0, 5))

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
        if self.checkPsiReached(0.0):
          #print("sStart=", self.sStart)
          self.inputsMsg.steering = self.steering
          self.inputsMsg.pedals = self.pedals
          #print("new state: MOVE_TO_STOP")
          self.state = State.MOVE_TO_STOP
      case State.MOVE_TO_STOP:
        self.t = self.t + self.p.dt
        psi = self.caroutputsMsg.psi
        s1 = self.caroutputsMsg.s[0]
        s2 = self.caroutputsMsg.s[1]
        if self.idsteering == 0:
          s1 = s1 + self.p.lr * np.cos(psi)
          s2 = s2 + self.p.lr * np.sin(psi)        
        t1 = self.t % self.pulse_period
        if t1 < self.pulse_dutycycle * self.pulse_period:
          self.inputsMsg.steering = self.pulse_steering
        else:
          self.inputsMsg.steering = self.steering
        if self.checkPsiReached(0.0):
          self.lap = self.lap + 1
          print("lap {0} from {1}".format(self.lap, self.lapsmax))
        psi1 = psi
        if psi < 0.0:
          psi1 = psi + 2.0 * np.pi
        psi1 = psi1 + self.lap * 2.0 * np.pi
        self.d = np.append(self.d, [[self.t, s1, s2, psi1, self.inputsMsg.steering ]], axis=0)
        if self.lap >= self.lapsmax:   
          self.inputsMsg.steering = self.steering
          self.inputsMsg.pedals = 0.0
          # remove last row
          self.d = self.d[:-1]
          # dump to csv file
          np.savetxt(self.csvfilename, self.d, delimiter=",")
          if self.steering >= 0.0:
            delta = min(self.steering * self.p.delta_max / self.p.deltan_max, self.p.delta_max)
          else:
            delta = max(self.steering * self.p.delta_min / self.p.deltan_min, self.p.delta_min)
          print("### pedals=", self.pedals, " steering=", self.steering)
          r = self.id.idRadius(self.d)
          EG = self.id.idEG(delta, r, self.lap, self.d)
          self.id.idStiffness(delta, r, self.lap, self.d)
          #print("new state: EXIT")
          self.state = State.EXIT
      case State.EXIT:
        self.state = State.EXIT
    self.inputsPub.publish(self.inputsMsg)
    if self.caroutputsMsg is not None:
      self.psikm1 = self.caroutputsMsg.psi    
    if self.state == State.EXIT:
      self.destroy_node()
      rclpy.shutdown()
      plt.show()

  def caroutputsCallback(self, msg):
    for m in msg.list:
      if m.carid == self.carid:
        self.caroutputsMsg = m
        self.step()

  def checkPsiReached(self, psiRef):
    dpsikm1= utils.subtractAngles(self.psikm1, psiRef)
    dpsi= utils.subtractAngles(self.caroutputsMsg.psi, psiRef)
    reached = (self.steering >= 0.0 and dpsikm1 < 0.0 and dpsikm1 > -np.pi*0.5 and dpsi >= 0.0 and dpsi < np.pi*0.5) or (self.steering < 0.0
      and dpsikm1 > 0.0 and dpsikm1 < np.pi*0.5 and dpsi <= 0.0 and dpsi > -np.pi*0.5)
    #print("dpsikm1=", dpsikm1, " dpsi=", dpsi, " reached=", reached)
    return reached
    
    
def main():
  # create ROS node
  rclpy.init(args=sys.argv)
  node = IdNode()
  rclpy.spin(node)
  node.destroy_node()

if __name__ == "__main__":
  main()
