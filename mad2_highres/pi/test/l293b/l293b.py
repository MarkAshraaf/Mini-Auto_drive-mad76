# /usr/bin/env python3

import RPi.GPIO as GPIO
import time

PIN = 13
PIN2 = 19

def setup():
    GPIO.setmode(GPIO.BCM)
    GPIO.setup(PIN, GPIO.OUT)
    GPIO.setup(PIN2, GPIO.OUT)
    
def gpiowrite(pin, on):
    GPIO.output(pin, on)
    

if __name__ == "__main__":
    setup()
    for i in range(10):
        gpiowrite(PIN, 1)
        gpiowrite(PIN2, 0)
        time.sleep(1)
        gpiowrite(PIN, 0)
        gpiowrite(PIN2, 1)
        time.sleep(1)
    GPIO.cleanup()

