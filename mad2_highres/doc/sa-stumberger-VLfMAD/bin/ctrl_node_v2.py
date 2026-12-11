# Autor: Robin Stumberger
# Project: ctrl node
# Version: 2
# Date of Changes: 18.11.2024

# Pygame
# https://www.pygame.org/docs/
# https://www.pygame.org/wiki/GettingStarted#Windows%20installation
# https://www.pygame.org/docs/ref/joystick.html


# ------------------- Info -------------------
# max 4 controller können eingelesen werden
# die controller müssen verbunden sein mit dem PI, erst dann darf gestartet werden
# aktuell ist die Zuteilung der controller zu den autos random
# Die controller Daten werden in einer List geseichert *controller_data*
# ein controller erhält immer zwei stellen linker joystick lenken (x-Achse) rechter joystick gas (y-Achse)


# imports
import pygame
import rclpy
from rclpy.node import Node

from mbmadmsgs.msg import CarInputs

# Pygame initialisieren
pygame.init()
pygame.joystick.init()

# Variablen        id pedals steering
controller_data = [0,   0,      0,       1, 0, 0, 2, 0, 0, 3, 0, 0]

# Anzahl der Controller
anz_controller = pygame.joystick.get_count()
id_controller = []


class ctrl_data_pub(Node):

    def __init__(self):
        super().__init__('ctrl_data_pub')
        # Fragen wegen QoS
        self.publisher_ = self.create_publisher(CarInputs, 'CarInputs', 10)
    

    def pub_ctrl_data(self):
        # Controller-Daten auslesen und speichern
        for i in range(anz_controller):
            controller = id_controller[i]
            # Daten für jeden Controller in einem Dictionary speichern
            controller_data[i] = {
                'carid': i,
                'pedals': controller.get_axis(0),  
                'steering': controller.get_axis(4)
            }

        for data in controller_data:
            msg = CarInputs()  # Neue Nachricht instanziieren

            msg.carid = data['carid']
            msg.pedals = data['pedals']
            msg.steering = data['steering']
            
            self.publisher_.publish(msg)  # Nachricht veröffentlichen
            self.get_logger().info(f"Published data for carid {msg.carid}, Pedals: {msg.pedals}, Steering: {msg.steering}")



def main(args=None):

    global anz_controller, id_controller

    # Controller einlesen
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