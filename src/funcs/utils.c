#define _POSIX_C_SOURCE 199309L

#include "utils.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// RETURNS IN BE
int get_local_ip(uint32_t dst_ip) {

  int fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  struct sockaddr_in sin;

  uint32_t ip_int = ntohl(sin.sin_addr.s_addr);
  sin.sin_addr.s_addr = dst_ip;
  sin.sin_family = AF_INET;
  sin.sin_port = htons(8080); // rand port
  socklen_t sin_len = sizeof(sin);
  int res = connect(fd, (struct sockaddr *)&sin, sin_len);
  if (res < 0) {
    close(fd);
    return -1;
  };

  getsockname(fd, (struct sockaddr *)&sin, &sin_len);

  close(fd);
  return sin.sin_addr.s_addr;
}

double get_time(void) {
  struct timespec ts;

  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (double)(ts.tv_sec) + (double)(ts.tv_nsec / 1e9);
}

unsigned short *make_rand_array(unsigned short start_port,
                                unsigned short end_port, unsigned short *arr) {

  int rand_num = 0;

  unsigned short buff = 0;
  int count = end_port - start_port + 1;

  for (int i = 0; i <= count; i++) {
    arr[i] = start_port + i;
  }

  for (int i = count - 1; i > 0; i--) {
    rand_num = rand() % (i + 1);
    buff = arr[i];
    arr[i] = arr[rand_num];
    arr[rand_num] = buff;
  }
  return arr;
}