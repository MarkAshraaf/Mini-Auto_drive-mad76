 #!/usr/bin/python
import spidev
import time


def write_pot(input):
    msb = input >> 8
    lsb = input & 0xFF
    spi.xfer([msb, lsb])

if __name__ == '__main__':
    dt = 0.01
    spi = spidev.SpiDev()
    spi.open(0, 0)
    spi.max_speed_hz = 976000

    while True:
        for i in range(0x00, 0xFF, 1):
            write_pot(i)
            print(i)
            time.sleep(dt)
        for i in range(0xFF, 0x00, -1):
            write_pot(i)
            print(i)
            time.sleep(dt)
    exit(0)
