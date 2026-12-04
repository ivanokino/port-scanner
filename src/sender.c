#include "sender.h"
#include "packet.h"
#include <stdlib.h>
#include <time.h>

void start_sending(struct scan_s *scan_s) {

  struct timespec ts = {0};
  char is_very_fast = 0;

  long random_range = 0;

  switch (scan_s->speed) {
  case VERY_SLOW:
    ts.tv_sec = 3;
    random_range = 50000000;
    break;
  case SLOW:
    ts.tv_nsec = 100000000;
    random_range = 30000000;
    break;
  case NORMAL:
    ts.tv_nsec = 10000000;
    random_range = 3000000;
    break;
  case FAST:
    ts.tv_nsec = 1000000;
    random_range = 500000;
    break;
  case VERY_FAST:
    is_very_fast = 1;
    break;
  }

  int local_ip = scan_s->local_ip;

  int sock_fd = scan_s->sock_fd;
  int current_port = scan_s->start_port;
  int end_port = scan_s->end_port;
  char *buff = scan_s->buff;

  unsigned short *ports = scan_s->ports_arr;
  struct sockaddr *sin_ptr = scan_s->sin_ptr;

  struct iphdr *ip = (struct iphdr *)buff;
  int dst_ip = scan_s->dst_ip;

  int pack_counter = 0;

  int arr_index_counter = 0;
  while (1) {
    if (current_port <= end_port) {

      if (is_very_fast != 1) {
        long prev_time = ts.tv_nsec;
        ts.tv_nsec += rand() % random_range;
        nanosleep(&ts, NULL);
        ts.tv_nsec = prev_time;
      }

      build_syn_packet(dst_ip, ports[arr_index_counter], buff, local_ip);
      sendto(sock_fd, buff, ntohs(ip->tot_len), 0, sin_ptr,
             sizeof(struct sockaddr));
      pack_counter++;
      current_port++;
      arr_index_counter++;
    } else {
      break;
    }
  }
}
