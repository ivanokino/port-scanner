#include "checksum_funcs.h"
#include "packet_build_funcs.h"
#include <errno.h>
#include <memory.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <poll.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#define SOURCE_PORT 8080

extern atomic_bool scan_finished;

void *thread_read(void *arg) {
  int fd = *((int *)(arg));
  struct pollfd fds[1];
  fds[0].fd = fd;
  fds[0].events = POLLIN;
  unsigned short recv_source_port;

  char resp_buff[1024] = {0};

  char is_printed[8192] = {0};
  struct sockaddr saddr_dst = {0};
  socklen_t saddr_len = sizeof(struct sockaddr);
  double finish_time = 0;

  while (1) {

    int res = poll((struct pollfd *)&fds, 1, 1000);

    if (res < 0) {
      if (errno == EINTR) { // iF EINTR RETRY
        continue;
      } else {
        perror("poll error"); // IF SOMETTHING VERY BAD - EXIT
        pthread_exit(NULL);
      }
    }
    if (atomic_load(&scan_finished)) {
      if (finish_time == 0.0)
        finish_time = get_time();

      if (get_time() - finish_time >= 4)
        pthread_exit(NULL);
    }

    if (!(fds[0].revents & POLLIN)) { // IF NO POLLIN RETRY
      continue;
    }

    // ONLY IF REVENTS == POLIN
    while (1) {

      ssize_t data = recvfrom(fd, resp_buff, 1024, 0,
                              (struct sockaddr *)&saddr_dst, &saddr_len);

      if (data < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
          break;
        } else if (errno == EINTR) {
          continue;
        } else
          break;
      }
      if (data >= 0) {

        if (data < sizeof(struct iphdr) + sizeof(struct tcphdr))
          continue;

        struct iphdr *recv_ip = (struct iphdr *)resp_buff;
        struct tcphdr *recv_tcp =
            (struct tcphdr *)(resp_buff + recv_ip->ihl * 4);

        if (recv_tcp->dest == htons(SOURCE_PORT) &&
            recv_tcp->syn == 1 && // syn - synchronize, ack - succes got packet,
            recv_tcp->ack == 1 && /*recv_ip->saddr == ip->daddr &&*/
            recv_ip->protocol == IPPROTO_TCP)

        {

          recv_source_port = ntohs(recv_tcp->source);

          if (!(is_printed[recv_source_port / 8] &
                1U << (recv_source_port % 8))) { // 1U looks like 10

            printf("port %d is open\n", ntohs(recv_tcp->source));
            is_printed[recv_source_port / 8] |= 1U << (recv_source_port % 8);
          }
        }

        // else printf("port %d is close\n", ntohs(recv_tcp->source));
        memset(resp_buff, 0, 1024);
        memset(&saddr_dst, 0, sizeof(saddr_dst));
      }
    }
  }
}
