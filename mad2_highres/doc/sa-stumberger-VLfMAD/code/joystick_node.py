#!/usr/bin/env python3

# Autor: Robin Stumberger
# Project: ctrl node
# Version: 0
# Date of Changes: 06.01.2025

# ------------------ Pygame ------------------
#    https://www.pygame.org/docs/
#    https://www.pygame.org/wiki/GettingStarted#Windows%20installation
#    https://www.pygame.org/docs/ref/joystick.html

# imports
import pygame
import rclpy
from rclpy.node import Node
import time

# import msg type
from mbmadmsgs.msg import CarInputs

class joystick_pub(Node):
    def __init__(self):
        super().__init__('joystick_pub')
                                                         #'mad/car?/carinputs' --> direkt driving
                                                         #'mad/car?/joystickinputs' --> indirekt driving
        self.publisher_ = self.create_publisher(CarInputs,"/mad/car" + str(car_id) + "/joystickinputs", 1) 
        self.timer = self.create_timer(0.01, self.read_ctrl_data)

    def read_ctrl_data(self): 
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')

        # Werte auslesen und an msg übergeben
        msg = CarInputs()
        msg.carid    = car_id
        if steering_mode == 1:
            # Links Gas und rechts lenken
            msg.pedals   = round(-1*joysticks[jostick_id_used].get_axis(1)*norm_pedals, 1)
            msg.steering = round(-1*joysticks[jostick_id_used].get_axis(3)*norm_steering, 1)
        else:
            # Reckts Gas und links lenken
            msg.pedals   = round(-1*joysticks[jostick_id_used].get_axis(4)*norm_pedals, 1)
            msg.steering = round(-1*joysticks[jostick_id_used].get_axis(0)*norm_steering, 1)

        self.publisher_.publish(msg)

        # zum testen ob richtig gepublished wurde
        # self.get_logger().info(f"Published data for carid {msg.carid}, Pedals: {msg.pedals}, Steering: {msg.steering}")
        # time.sleep(1)


# Pygame initialisieren
pygame.init()
pygame.joystick.init()

joystick_count = pygame.joystick.get_count()

# Variablen
car_id = 0
norm_steering = 0.8
norm_pedals = 1
jostick_id_used = 0
steering_mode = 0

def main(args=None):

    global car_id, joysticks, jostick_id_used, norm_steering, norm_pedals, steering_mode
    joysticks = []

    # check for joysticks
    if joystick_count == 0:
        print("\n Please connect a joystick via bluetooth or usb cable and start the programm again!")
        pygame.quit()
        exit()

    #elif joystick_count == 1:
     #   joystick = pygame.joystick.Joystick(0)
      #  joystick.init()
       # joysticks.append(joystick)
        #print("Only one joystick connected --> auto choose!")
        

    else:
        for i in range(joystick_count):
            joystick = pygame.joystick.Joystick(i)
            joystick.init()
            joysticks.append(joystick)

        # choosing controller
        # ----------------------------------------------------------------------------------------------------------------------------
        #print("\nMany joysticks connected --> you have to choose!")
        running = True
        print("\nPlease press the A button on the controller you want to play with.")
        while running:
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    print('Exit')    

            if event.type == pygame.JOYBUTTONDOWN:
                if event.button == 0:
                    jostick_id_used = event.joy 
                    # print("\n" + str(jostick_id_used) + "\n" )
                    pygame.time.delay(800)
                    running = False 

    # choosinmg car
    # ----------------------------------------------------------------------------------------------------------------------------
    running = True
    print("\nPlease use the left joystick (moving to left -1 and right +1) to choose one of the unused cars. \nyellow  --> 0 \norange  --> 1 \nblue    --> 2 \ngreen   --> 3\n")
    print("Press A to confirm!")
    print("Current car id: " + str(car_id))
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')    

        if jostick_id_used == event.joy:
            if event.type == pygame.JOYAXISMOTION:
                if event.axis == 0:
                    if event.value > 0:
                        if car_id == 3:
                            pass
                        else:
                            car_id += 1      
                            print("Current car id: " + str(car_id))
                            pygame.time.delay(800)
                    elif event.value < 0:
                        if car_id == 0:
                            pass
                        else:
                            car_id -= 1
                            print("Current car id: " + str(car_id))
                            pygame.time.delay(800)       

            elif event.type == pygame.JOYBUTTONDOWN:
                if event.button == 0:
                    print("\nYou have locked the car with the id: " + str(car_id))
                    pygame.time.delay(800)
                    running = False

    # choosing steering mode
    # ----------------------------------------------------------------------------------------------------------------------------
    running = True
    print("\nPlease use the left joystick (moving to left -1 and right +1) to choose one your steeing type. \n0 --> right joystick throtte and left joystick steering \n1 --> left joystick throtte and right joystick steering \n")
    print("Press A to confirm!")
    print("Current steering mode: " + str(steering_mode))
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                print('Exit')    

        if jostick_id_used == event.joy:
            if event.type == pygame.JOYAXISMOTION:
                if event.axis == 0:
                    if event.value > 0:
                        if steering_mode == 0:
                            steering_mode += 1      
                            print("Current steering mode: " + str(steering_mode))
                            pygame.time.delay(800)
                        else:
                            pass
                    elif event.value < 0:
                        if steering_mode == 1:
                            steering_mode -= 1
                            print("Current steering mode: " + str(steering_mode))
                            pygame.time.delay(800)
                        else:
                            pass
                                

            elif event.type == pygame.JOYBUTTONDOWN:
                if event.button == 0:
                    print("\nYou have locked the steering mode: " + str(steering_mode))
                    pygame.time.delay(800)
                    running = False

    # print all configs
    # ----------------------------------------------------------------------------------------------------------------------------
    print("----- Configuration completed -----")
    print("Your settings are: ")
    print("Controller       : "+str(jostick_id_used))
    

    if car_id   == 0: print("Car              : yellow")
    elif car_id == 1: print("Car              : orange")
    elif car_id == 2: print("Car              : blue")
    elif car_id == 3: print("Car              : green")
    else: pass

    if steering_mode == 0: print("Driving style    : left steering  | right gas")
    elif steering_mode == 1: print("Driving style    : right steering | left gas")
    else: pass

    print("Have fun!")


    rclpy.init(args=args)
    data_pub = joystick_pub()
    rclpy.spin(data_pub)
    data_pub.destroy_node()
    rclpy.shutdown()    

   

if __name__=='__main__':
    main()


