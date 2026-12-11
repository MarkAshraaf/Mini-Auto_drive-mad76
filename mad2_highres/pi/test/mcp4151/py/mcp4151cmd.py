#!/usr/bin/python
import spidev
import time
import sys


def write_pot(input):
    msb = input >> 8
    lsb = input & 0xFF
    spi.xfer([msb, lsb])

if __name__ == '__main__':
    cmd = 0x7F
    if len(sys.argv) > 1:
        cmd = int(sys.argv[1])
    dt = 0.01
    spi = spidev.SpiDev()
    spi.open(0, 0)
    spi.max_speed_hz = 976000

    write_pot(cmd)
    exit(0)

