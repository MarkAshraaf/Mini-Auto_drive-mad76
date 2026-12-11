#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/spi/spidev.h> 
#include <sys/ioctl.h>

int main(int argc, char *argv[]) {
    int fd;
    char *device = "/dev/spidev0.0"; // Replace with your SPI device
    unsigned char buf[10];
    int ret;
    unsigned char steering = 0x7F;
    unsigned char pedals = 0x7F;

    // read args
    if (argc > 1) {
        pedals = atoi(argv[1]);
    }
    if (argc > 2) {
        steering = atoi(argv[2]);
    }


    // Open SPI device
    fd = open(device, O_RDWR);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    // Configure SPI settings (optional)
    // For example, to set clock speed to 1 MHz:
    int speed = 1000000;
    ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);

    // Send and receive data
    buf[0] = 0x11; // Command to send
    buf[1] = pedals; // Data to send
    ret = write(fd, buf, 2);
    if (ret < 0) {
        perror("write steering");
        return -1;
    }
    buf[0] = 0x12; // Command to send
    buf[1] = steering; // Data to send
    ret = write(fd, buf, 2);
    if (ret < 0) {
        perror("write pedals");
        return -1;
    }

    close(fd);
    return 0;
}