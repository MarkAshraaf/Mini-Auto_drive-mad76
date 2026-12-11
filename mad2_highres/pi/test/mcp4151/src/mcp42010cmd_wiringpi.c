#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include <wiringPiSPI.h>

#define SPI_CHANNEL 0
#define SPI_SPEED 1000000 // 1 MHz

int main(int argc, char *argv[]) {
    unsigned char buf[2];
    int ret;
    unsigned char pedals = 0x7F;
    unsigned char steering = 0x7F;
    
    // Read args
    if (argc > 1) {
        pedals = atoi(argv[1]);
    }
    if (argc > 2) {
        steering = atoi(argv[2]);
    }

    // Initialize WiringPi and SPI
    if (wiringPiSetup() == -1) {
        perror("wiringPiSetup");
        return -1;
    }

    if (wiringPiSPISetup(SPI_CHANNEL, SPI_SPEED) == -1) {
        perror("wiringPiSPISetup");
        return -1;
    }

    // Send and receive data
    buf[0] = 0x11; // Command to send
    buf[1] = pedals; // Data to send
    ret = wiringPiSPIDataRW(SPI_CHANNEL, buf, 2);
    if (ret == -1) {
        perror("wiringPiSPIDataRW steering");
        return -1;
    }

    buf[0] = 0x12; // Command to send
    buf[1] = steering; // Data to send
    ret = wiringPiSPIDataRW(SPI_CHANNEL, buf, 2);
    if (ret == -1) {
        perror("wiringPiSPIDataRW pedals");
        return -1;
    }

    return 0;
}