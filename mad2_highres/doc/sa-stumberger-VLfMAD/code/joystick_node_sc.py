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
#    Single car !
#    zum testen kann 1 Controller eingelesen werden 
#    der controller muss verbunden sein mit dem PI, erst dann darf gestartet werden
#    aktuell ist die Zuteilung des controllers manuell zu tätigen
#    der controller erhält immer zwei stellen linker joystick lenken (x-Achse) rechter joystick gas (y-Achse) 
#    in diesem code werden die eingegangen joystick signale weiter gesendet an die Curb_Ctrl_Node
#    Topic --> mad/car0/joystickinputs


# imports
import pygame
import rclpy
from rclpy.node import Node
import time

# import msg type
from mbmadmsgs.msg import CarInputs


class joystick_data_pub(Node):

    def __init__(self):
        super().__init__('joystick_data_pub')
        self.publisher_ = self.create_publisher(CarInputs,'mad/car0/joystickinputs', 1)
        self.timer = self.create_timer(0.01, self.read_ctrl_data)

    # publishing cltr data
    def read_ctrl_data(self):
        
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')

        # Werte auslesen und an msg übergeben
        msg = CarInputs()   
        msg.carid    = car_id
        msg.pedals   = round(-1*id_controller[nr_ctrl].get_axis(4)*norm_pedals, 1)
        msg.steering = round(-1*id_controller[nr_ctrl].get_axis(0)*norm_steering, 1)

        # Links Gas und rechts lenken
        # msg.pedals   = round(-1*id_controller[nr_ctrl].get_axis(1)*norm_pedals, 1)
        # msg.steering = round(-1*id_controller[nr_ctrl].get_axis(3)*norm_steering, 1)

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
norm_steering = 0.8
norm_pedals = 1

def main(args=None):

    global car_id, id_controller, nr_ctrl, norm_steering, norm_pedals


    # Read in which car shell be handcontrolled
    car_id = int(input('Which car (0-3) shell be used?: '))
    nr_ctrl = int(input('Which controller (nr. der angesteckten ctrl ist max) shell be used?: '))


    # Controller einlesen (etwas unnötig als schleife da nur ctrller 0 genutzt werden kann)
    for i in range(anz_controller):
        joystick = pygame.joystick.Joystick(i)
        joystick.init()
        id_controller.append(joystick)


    rclpy.init(args=args)
    data_pub = joystick_data_pub()
    rclpy.spin(data_pub)
    data_pub.destroy_node()
    rclpy.shutdown()


if __name__=='__main__':
    main()
