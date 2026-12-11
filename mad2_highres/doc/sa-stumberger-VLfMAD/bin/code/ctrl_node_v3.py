#!/usr/bin/env python3

# Autor: Robin Stumberger
# Project: ctrl node
# Version: 3
# Date of Changes: 22.11.2024

# ------------------ Pygame ------------------
#    https://www.pygame.org/docs/
#    https://www.pygame.org/wiki/GettingStarted#Windows%20installation
#    https://www.pygame.org/docs/ref/joystick.html 

# ------------------- Info -------------------
# Die Anzanhl der angeschlossenen Controller entscheidet wie viele Autos Hangesteuert werden
# Die Controller müssen vor dem Start dieses Programmes angeschlossen sein
# Auto zu Controller oder Controller zu Auto Zuteilung ist "random"
# Lenken und Gasgeben wird direkt in mad/car0/carinputs gepublished
# wichtig ist die card msg.carid die muss zum Auto passen


# imports
import pygame
import rclpy
from rclpy.node import Node

# import msg type
from mbmadmsgs.msg import CarInputs


class ctrl_data_pub(Node):

    def __init__(self):
        super().__init__('ctrl_data_pub')
        self.pub_car = self.create_publisher(CarInputs,topic_name[0], 1)
        self.timer = self.create_timer(0.001, self.read_ctrl_data)


    def read_ctrl_data(self):
        
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')

        msg = CarInputs()

        # Werte auslesen, an msg übergeben und publishen
        for i in range(min(anz_controller,MAX_CARS)):
            msg.carid    = i
            msg.pedals   = round(-1*id_controller[i].get_axis(4), 1)
            msg.steering = round(-1*id_controller[i].get_axis(0), 1)
            self.pub_car.publish(msg)

       

# Pygame initialisieren
pygame.init()
pygame.joystick.init()

# Anzahl der Controller
anz_controller = pygame.joystick.get_count()
id_controller = []

# Variablen
MAX_CARS = 4
topic_name = ['mad/car0/carinputs', 'mad/car1/carinputs', 'mad/car2/carinputs', 'mad/car3/carinputs']


def main(args=None):

    global car_id, id_controller, topic_name, MAX_CARS

    for i in range(anz_controller):
        joystick = pygame.joystick.Joystick(i)
        joystick.init()
        id_controller.append(joystick)


    rclpy.init(args=args)
    data_pub = ctrl_data_pub()
    rclpy.spin(data_pub)
    data_pub.destroy_node()
    rclpy.shutdown()


if __name__=='__main__':
    main()
