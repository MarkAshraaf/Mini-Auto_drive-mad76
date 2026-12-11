#!/usr/bin/env python3

# Autor: Robin Stumberger
# Project: ctrl node
# Version: 0
# Date of Changes: 22.11.2024

# ------------------ Pygame ------------------
#    https://www.pygame.org/docs/
#    https://www.pygame.org/wiki/GettingStarted#Windows%20installation
#    https://www.pygame.org/docs/ref/joystick.html 

# ------------------- Info -------------------
#    zum testen kann 1 Controller eingelesen werden 
#    der controller muss verbunden sein mit dem PI, erst dann darf gestartet werden
#    aktuell ist die Zuteilung des controllers manuell zu tätigen
#    der controller erhält immer zwei stellen linker joystick lenken (x-Achse) rechter joystick gas (y-Achse) 


# imports
import pygame
import rclpy
from rclpy.node import Node
import time

# import msg type
from mbmadmsgs.msg import CarInputs


class ctrl_data_pub(Node):

    def __init__(self):
        super().__init__('ctrl_data_pub')
        self.publisher_ = self.create_publisher(CarInputs,topic_name[car_id], 1)
        self.timer = self.create_timer(0.01, self.read_ctrl_data)

    # publishing cltr data
    def read_ctrl_data(self):
        
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')

        # Werte auslesen und an msg übergeben
        msg = CarInputs()   
        msg.carid    = car_id
        msg.pedals   = round(-1*id_controller[0].get_axis(4), 1)
        msg.steering = round(-1*id_controller[0].get_axis(0), 1)

        self.publisher_.publish(msg)

        # zum testen ob richtig gepublished wurde
        self.get_logger().info(f"Published data for carid {msg.carid}, Pedals: {msg.pedals}, Steering: {msg.steering}")
        # time.sleep(1)


# Pygame initialisieren
pygame.init()
pygame.joystick.init()

# Anzahl der Controller
anz_controller = pygame.joystick.get_count()
id_controller = []

# Variablen
car_id = 0
topic_name = ['mad/car0/carinputs', 'mad/car1/carinputs', 'mad/car2/carinputs', 'mad/car3/carinputs']


def main(args=None):

    global car_id, id_controller, topic_name

    # Controller einlesen (etwas unnötig als schleife da nur ctrller 0 genutzt werden kann)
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
