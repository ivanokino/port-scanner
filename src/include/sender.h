#ifndef SCANS
#define SCANS
#include "options.h"
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdatomic.h>

enum speed {
  VERY_SLOW, // ~54.5 hours for all ports
  SLOW,      // ~1.5 hours for all ports
  NORMAL,    // ~10-12 mins for all ports
  FAST,      // ~1 -1.5 mins for all ports
  VERY_FAST  // depends on the network speed
};

struct scan_s {
  int sock_fd;
  int local_ip;
  int speed;
  int start_port;
  int end_port;
  int dst_ip; // in BE
  unsigned short *ports_arr;

  char *buff;

  struct sockaddr *sin_ptr;
};

void start_sending(struct scan_s *scan_s);

#endif