//
// Listen on UDP
// nc -u -l 3000| hexdump -e '2/1 "%0.2x " "\n"'
//

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <time.h>
#include <errno.h>

#define PORT (3000)

#define SERVERADDRESS "127.0.0.1"
#define MSG_SIZE 2


uint8_t msg[MSG_SIZE] = { 0U, 0U };

int main(int argc, char **argv)
{
    printf("Configure socket...\n");
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        fprintf(stderr, "Error opening socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server;
    bzero((char*)&server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(SERVERADDRESS);
    server.sin_port = htons(PORT);

    printf("Send UDP data...\n");
    for (;;) {
      msg[0] += 1U;
      msg[1] -= 1U;
      if (sendto(sockfd, msg, MSG_SIZE, 0,
               (const struct sockaddr*)&server, sizeof(server)) < 0) {
            fprintf(stderr, "Error in sendto()\n");
            return EXIT_FAILURE;
      }
      printf("%u %u sent\n", msg[0], msg[1]);
      usleep(1000);
    }
    printf("Finished...\n");

    return EXIT_SUCCESS;
}
