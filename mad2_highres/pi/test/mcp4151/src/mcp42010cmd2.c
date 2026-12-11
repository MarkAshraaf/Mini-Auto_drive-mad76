#include <stdio.h>
#include <stdlib.h>
#include <wiringPi.h>
#include <wiringPiSPI.h>

#define SPI_CHANNEL 0
#define SPI_SPEED 1000000 // 1 MHz
#define CS_PIN 23

int main(int argc, char *argv[]) {
    unsigned char buf[2];
    int ret;
    unsigned char steering = 0x7F;
    unsigned char pedals = 0x7F;
    unsigned char steering2 = 0x7F;
    unsigned char pedals2 = 0x7F;

    // Read args
    if (argc > 1) {
        pedals = atoi(argv[1]);
    }
    if (argc > 2) {
        steering = atoi(argv[2]);
    }
    if (argc > 3) {
        pedals2 = atoi(argv[3]);
    }
    if (argc > 4) {
        steering2 = atoi(argv[4]);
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

    if (wiringPiSetupGpio() == -1) {
        perror("wiringPiSetupGpio");
        return -1;
    }

    // config CS pin
    pinMode(CS_PIN, OUTPUT);
    digitalWrite(CS_PIN, HIGH);




    // Send and receive data
    buf[0] = 0x11; // Command to send
    buf[1] = pedals2; // Data to send
    buf[2] = 0x11; // Command to send
    buf[3] = pedals; // Data to send
    digitalWrite(CS_PIN, LOW);
    ret = wiringPiSPIDataRW(SPI_CHANNEL, buf, 4);
    if (ret == -1) {
        perror("wiringPiSPIDataRW steering");
        return -1;
    }
    digitalWrite(CS_PIN, HIGH);
    

    buf[0] = 0x12; // Command to send
    buf[1] = steering2; // Data to send
    buf[2] = 0x12; // Command to send
    buf[3] = steering; // Data to send
    digitalWrite(CS_PIN, LOW);
    ret = wiringPiSPIDataRW(SPI_CHANNEL, buf, 4);
    if (ret == -1) {
        perror("wiringPiSPIDataRW pedals");
        return -1;
    }
    digitalWrite(CS_PIN, HIGH);

    return 0;
}