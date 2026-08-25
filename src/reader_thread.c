

#include "checksum_funcs.h"
#include "packet_build_funcs.h"
#include <memory.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <stdio.h>
#include <stdlib.h>

#define SOURCE_PORT 8080

void *thread_read(void *arg) {

  unsigned short recv_source_port;
  int fd = *((int *)(arg));

  char resp_buff[1024] = {0};

  char is_printed[8192] = {0};
  struct sockaddr saddr_dst = {0};
  socklen_t saddr_len = sizeof(struct sockaddr);

  double now = 0;
  double last = get_time();
  while (1) {

    ssize_t data = recvfrom(fd, resp_buff, 1024, 0,
                            (struct sockaddr *)&saddr_dst, &saddr_len);

    if (data >= 0) {

      if (data < sizeof(struct iphdr) + sizeof(struct tcphdr))
        continue;

      struct iphdr *recv_ip = (struct iphdr *)resp_buff;
      struct tcphdr *recv_tcp = (struct tcphdr *)(resp_buff + recv_ip->ihl * 4);

      if (recv_tcp->dest == htons(SOURCE_PORT) &&
          recv_tcp->syn == 1 && // syn - synchronize, ack - succes got packet,
          recv_tcp->ack == 1 && /*recv_ip->saddr == ip->daddr &&*/
          recv_ip->protocol == IPPROTO_TCP)

      {

        last = get_time();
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

    } else {
      now = get_time();
      if (now - last >= 4.0) {
        return (void *)NULL;
      }
    }
  }
}
