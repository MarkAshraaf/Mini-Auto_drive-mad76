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

static bool running = true;

void signal_handler(int signum) {
  fprintf(stderr, "\n\nReceived signal: %d.\nStopping threads...\n", signum);
  running = false;
}

int
main(int argc, char *argv[])
{
  char buf[QUEUE_MSGSIZE+1];

  signal(SIGINT, signal_handler);

  struct mq_attr attr = QUEUE_ATTR_INITIALIZER;
  mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_RDONLY, QUEUE_PERMS, &attr);
  if (mq < 0) {
    handle_error("mq_open");
  }

  while (running) {
    ssize_t nr = mq_receive(mq, buf, QUEUE_MSGSIZE+1, NULL);
    if (nr == -1) {
      handle_error("mq_receive");
    }
    buf[nr] = '\0';
    printf("message received: '%s'\n", buf);
  }

  printf("Cleaning up ...\n");
  mq_close(mq);
  mq_unlink(QUEUE_NAME);

  return EXIT_SUCCESS;
}
