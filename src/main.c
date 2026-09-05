#include "packet.h"
#include "options.h"
#include "utils.h"
#include "pthread.h"
#include "reader_thread.h"
#include "time.h"
#include "sender.h"
#include <arpa/inet.h>
#include <errno.h>
#include <getopt.h>

#include <unistd.h>

#include <netinet/in.h>
#include <netinet/ip.h>
#include <poll.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SOURCE_PORT 8080

atomic_bool scan_finished = 0;

int main(int argc, char *argv[]) {
  static struct option options[] = {{"all", no_argument, 0, 'a'},
                                    {"ports", required_argument, 0, 'p'},
                                    {"help", no_argument, 0, 'h'},
                                    {"speed", required_argument, 0, 's'},
                                    {0, 0, 0, 0}

  };
  srand(time(NULL));

  int opt;
  char *dst_ip;
  int start_port, end_port;

  if (*argv[1] != '-') {
    dst_ip = argv[1];
    optind = 2;
  } else {

    dst_ip = "127.0.0.1";
  }

  unsigned int dst_ip_int;
  inet_pton(AF_INET, dst_ip, &dst_ip_int);

  uint32_t local_ip = get_local_ip(dst_ip_int);

  int speed = 3;
  while ((opt = getopt_long(argc, argv, "ahp:s:", options, NULL)) != -1) {
    switch (opt) {
    case 'a':
      start_port = 1;
      end_port = 65535;
      break;
    case 'h':
printf("-a - scan all ports\n"
           "-p - write ports to scan (example: -p 1000-5000)\n"
           "-s [0-4] - speed modes (0: VERY_SLOW, 1: SLOW, 2: NORMAL, 3: FAST, 4: VERY_FAST)\n");

      return 0;

    case 'p': {

      struct ports ports;

      ports = parse_p(optarg);

      start_port = ports.start_port;
      end_port = ports.end_port;

      if (start_port < 0)
        start_port = 1;
      if (end_port >= 65536)
        end_port = 65535;

      break;
    }
    case 's':
      speed = strtol(optarg, NULL, 10);
      break;
    }
  }

  unsigned short *ports_arr =
      malloc((end_port - start_port + 1) * sizeof(unsigned short));

  char buff[4096] = {0};

  int sock_fd = socket(PF_INET, SOCK_RAW | SOCK_NONBLOCK, IPPROTO_TCP);
  if (sock_fd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  struct sockaddr_in sin = {0};
  struct sockaddr *sin_ptr = (struct sockaddr *)&sin;


  int one = 1;
  int bs = 100 * 1024 * 1024; // big buffer

  setsockopt(sock_fd, IPPROTO_IP, IP_HDRINCL, &one, sizeof(int));
  setsockopt(sock_fd, SOL_SOCKET, SO_RCVBUF, &bs, sizeof(bs));

  sin.sin_family = AF_INET;
  sin.sin_port = htons(start_port);
  sin.sin_addr.s_addr = inet_addr(dst_ip);

  make_rand_array(start_port, end_port, ports_arr);



  unsigned long int thread_id, create_status;
  create_status =
      pthread_create(&thread_id, NULL, (void *)thread_read, (void *)&sock_fd);
  if (create_status) {
    printf("error in pthread_create\n");
    return 1;
  }

  struct scan_s data;
    data.sock_fd = sock_fd;
    data.local_ip = local_ip;
    data.speed = speed;
    data.buff = buff;
    data.start_port = start_port;
    data.end_port = end_port;
    data.ports_arr = ports_arr;
    data.sin_ptr = sin_ptr;
    data.dst_ip  = dst_ip_int;
  


  start_sending((struct scan_s*)&data);


  atomic_store(&scan_finished, 1);
  pthread_join(thread_id, NULL);
  close(sock_fd);
  return 0;
}
