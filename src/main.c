#include "checksum_funcs.h"
#include "options_parse.h"
#include "packet_build_funcs.h"
#include "pthread.h"
#include "rand_funcs.h"
#include "reader_thread.h"
#include "time.h"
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

  uint32_t local_ip = get_local_ip(dst_ip);

  while ((opt = getopt_long(argc, argv, "ahp:", options, NULL)) != -1) {
    switch (opt) {
    case 'a':
      start_port = 1;
      end_port = 65535;
      break;
    case 'h':
      printf("-a - scan all ports\n-p - write ports to scan(example: -p "
             "1000-5000\n");

      return 0;

    case 'p': {
      struct ports ports = parse_p(optarg);
      start_port = ports.start_port;
      end_port = ports.end_port;

      if (start_port < 0)
        start_port = 1;
      if (end_port >= 65536)
        end_port = 65535;

      break;
    }
    }
  }

  unsigned short *ports =
      malloc((end_port - start_port + 1) * sizeof(unsigned short));

  char buff[4096] = {0};

  int sock_fd = socket(PF_INET, SOCK_RAW | SOCK_NONBLOCK, IPPROTO_TCP);
  if (sock_fd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }
  struct sockaddr_in sin = {0};
  const struct sockaddr *sin_ptr = (const struct sockaddr *)&sin;
  struct iphdr *ip = (struct iphdr *)buff;
  struct pseudo_tcp pseudo = {0};
  struct tcphdr *tcp = (struct tcphdr *)(buff + sizeof(struct iphdr));

  int one = 1;
  int bs = 100 * 1024 * 1024; // big buffer

  setsockopt(sock_fd, IPPROTO_IP, IP_HDRINCL, &one, sizeof(int));
  setsockopt(sock_fd, SOL_SOCKET, SO_RCVBUF, &bs, sizeof(bs));

  sin.sin_family = AF_INET;
  sin.sin_port = htons(start_port);
  sin.sin_addr.s_addr = inet_addr(dst_ip);

  make_rand_array(start_port, end_port, ports);

  int current_port = start_port;

  int pack_counter = 0;

  int arr_index_counter = 0;

  unsigned long int thread_id, create_status;
  create_status =
      pthread_create(&thread_id, NULL, (void *)thread_read, (void *)&sock_fd);
  if (create_status) {
    printf("error in pthread_create\n");
    return 1;
  }
  struct timespec ts = {0};
  ts.tv_nsec = 10000000;

  while (1) {
    if (current_port <= end_port) {
      // nanosleep(&ts, NULL);
      if (pack_counter == 50) {
        nanosleep(&ts, NULL);
        pack_counter = 0;
      }

      build_syn_packet(dst_ip, ports[arr_index_counter], buff, local_ip);
      sendto(sock_fd, buff, ntohs(ip->tot_len), 0, sin_ptr, sizeof(sin));
      pack_counter++;
      current_port++;
      arr_index_counter++;
    } else {
      break;
    }
  }
  atomic_store(&scan_finished, 1);

  pthread_join(thread_id, NULL);
  close(sock_fd);
  return 0;
}
