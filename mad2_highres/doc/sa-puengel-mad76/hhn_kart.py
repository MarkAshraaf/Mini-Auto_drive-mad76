#main programm to control a 1:76 rc car
#author: Thilo Püngel
#Version: 1
#Date of Version: 06.05.24
#https://abyz.me.uk/rpi/pigpio/index.html -> ref. for pigpio lib
#https://www.pygame.org/docs/ -> ref. for pygame lib

#imports

import pygame
import time
import os
os.system("sudo pigpiod -s 5")   #Shell pigpiod -> ignore error msg, that shows if pigpiod is already initialized / -s 5 -> sample rate of 5 us for 8kHz pwm
import pigpio

#GPIO Pins for karts (GPIO number)
kart1steerGPIO = 26 #pin 37
kart1gasGPIO = 19   #pin 35

kart2steerGPIO = 21 #pin 40
kart2gasGPIO = 20   #pin 38


#object class for gamepads
#initialize gamepads so user can choose inputs
#update values to normalize outputs
class gamepadKart():
    
    index = 0
    button_pressed = 0
    button_released = 0
    gas_forward = 0
    gas_reverse = 0
    axis_moved = 0
    steer_axis = 0
    steer_in = 0
    gas_value = 0
    steer_value = 0
    
    #teach mode at start of program (complete once per gamepad)
    #steering must be analog axis
    #gas must be 2 buttons (forward/reverse)
    def __init__(self, joystick_id):
        self.index = joystick_id
        print("teaching gamepad" + str(self.index))
        pygame.event.get()
   
        print("press and hold gas button")
        event = pygame.event.wait()
        self.button_pressed = event.type
        self.gas_forward = event.dict["button"]
        time.sleep(0.2)
        
        print("release gas button")
        event = pygame.event.wait()
        self.button_released = event.type
        pygame.event.get()
        time.sleep(0.2)
        
        print("press and hold reverse button")
        event = pygame.event.wait()
        self.gas_reverse = event.dict["button"]
        time.sleep(0.2)
        
        print("release reverse button")
        pygame.event.wait()
        time.sleep(0.2)
        
        while True:
            print("steer until value is greater than 0.9")
            pygame.event.get()
            for i in range(10):
                event = pygame.event.wait()
                self.axis_moved = event.type
                self.steer_axis = event.dict["axis"]
                self.steer_in = event.dict["value"]
                print(self.steer_in)
                time.sleep(0.05)
                if (abs(self.steer_in) >= 0.9):
                    print("gamepad " + str(self.index) + " initialized")
                    return
        
    
    #get new values from gamepad after joystick event was triggered
    def update_values(self, event):
        if event.type == self.axis_moved:
            if event.dict["axis"] == self.steer_axis:
                self.steer_value = event.dict["value"]

        elif event.type == self.button_pressed:
            if event.dict["button"] == self.gas_forward:
                self.gas_value = 1
            elif event.dict["button"] == self.gas_reverse:
                self.gas_value = -0.3
                
        elif event.type == self.button_released:
            self.gas_value = 0
                
        #output value range [-1:1]
        return self.steer_value, self.gas_value
        
        
#object class for cars (karts)
#initialize kart
#update steer and gas values
class kart():
    
    gas_value = 0
    steer_value = 0
    
    steer_pin = 0
    gas_pin = 0
    
    pi = pigpio.pi()
    
    #500Hz at 1mF and 100Ohm RC filter
    #2kHz at 10uF and 1kOhm
    #8kHz at 10uF and 200Ohm (8kHz max at 5us deamon period)
    pwm_freq = 8000
    
    steer_pwm = 0
    gas_pwm = 0
    
    #kart is defined by 2 pwm outputs from RPi 
    #optional pins are GPIO[2:26], Pinout[3,5,7,8,10,11,12,13,15,16,18,19,21,22,23,24,26,29,31,32,33,35,36,37,38,40]
    def __init__(self, pin1_steer, pin2_gas):
        self.steer_pin = pin1_steer
        self.gas_pin = pin2_gas
        
        self.pi.set_mode(self.steer_pin, pigpio.OUTPUT)
        self.pi.set_mode(self.gas_pin, pigpio.OUTPUT)

        self.pi.set_PWM_frequency(self.steer_pin, self.pwm_freq)
        self.pi.set_PWM_frequency(self.gas_pin, self.pwm_freq)
        
        
    #update pwm outputs for steer and gas
    #input value range [-1:1]
    def update_kart(self, update_steer_value, update_gas_value):

        #duty cycle varies from 0 to 255 (8 Bit)
        self.pi.set_PWM_dutycycle(self.steer_pin, update_steer_value*127+128)
        self.pi.set_PWM_dutycycle(self.gas_pin, update_gas_value*127+128)
        

    
#gamepads init
pygame.init()

joystick_count = pygame.joystick.get_count()
joysticks = [pygame.joystick.Joystick(x) for x in range(joystick_count)]

print("number of joysticks: " + str(joystick_count))

kartGamepads = []

for gamepad in joysticks:
    gamepad.init()
    kartGamepads.append(gamepadKart(gamepad.get_id()))
    time.sleep(1)

#kart init -> hard coded to 2 karts (possible user input for variable amount of karts)
karts = []
karts.append(kart(kart1steerGPIO,kart1gasGPIO))
karts.append(kart(kart2steerGPIO,kart2gasGPIO))

#loop time calculation
start = 0
counter = 0
time_array = []
overalltime = 0
meantime = 0

while True:

    #wait for gamepad event
    event = pygame.event.wait()

    start = time.time_ns()
    
    #get values from gamepad
    steer_value, gas_value = kartGamepads[event.dict["joy"]].update_values(event)
    #send values to corresponding kart
    karts[event.dict["joy"]].update_kart(steer_value, gas_value)
    
    counter += 1
    time_array.append(time.time_ns()-start)
        
    if counter>49:
        counter = 0
        for slot in time_array:
            overalltime += slot
        meantime = overalltime/len(time_array)
        overalltime = 0
        time_array.clear()
        print("mean time loops: " + str(meantime) + "ns")
