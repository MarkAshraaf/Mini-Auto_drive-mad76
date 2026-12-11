#!/usr/bin/python
import spidev
import time
import sys


if __name__ == '__main__':
    pedals = 0x7F
    steering = 0x7F
    if len(sys.argv) > 1:
        pedals = int(sys.argv[1])
    if len(sys.argv) > 2:
        steering = int(sys.argv[2])
    dt = 0.01
    spi = spidev.SpiDev()
    spi.open(0, 0)
    spi.max_speed_hz = 976000

    spi.xfer([0x11, pedals])
    spi.xfer([0x12, steering])
    spi.close()
    exit(0)

