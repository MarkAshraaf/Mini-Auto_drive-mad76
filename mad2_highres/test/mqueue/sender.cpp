#include <pthread.h>
#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#define handle_error(msg) \
  do { perror(msg); exit(EXIT_FAILURE); } while (0)

#define QUEUE_NAME  "/test_queue" /* Queue name. */
#define QUEUE_PERMS ((int)(0644))
#define QUEUE_MAXMSG  10 /* Maximum number of messages. */
#define QUEUE_MSGSIZE 100 /* Length of message. */
#define QUEUE_ATTR_INITIALIZER ((struct mq_attr){0, QUEUE_MAXMSG, QUEUE_MSGSIZE, 0, {0}})
#define QUEUE_MAX_PRIO ((int)(9))

int
main(int argc, char *argv[])
{
  mqd_t mqdes;
  char payload[QUEUE_MSGSIZE];

  mqdes = mq_open(QUEUE_NAME, O_WRONLY);
  if (mqdes == (mqd_t) -1)
    handle_error("mq_open");

  for (int i=0; i<100000; ++i) {
    int len = snprintf(payload, QUEUE_MSGSIZE, "msg%04d", i);
    if (mq_send(mqdes, payload, len, 1) < 0) {
      handle_error("mq_send failed");
    }
    printf("message sent: '%s'\n", payload);
    sleep(1);
  }

  mq_close(mqdes);

  return EXIT_SUCCESS;
}
