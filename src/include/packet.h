#ifndef PACK_BUILD
#define PACK_BUILD

#include <netinet/ip.h>
#define IP_DF 0x4000

#include <arpa/inet.h>
#include <linux/tcp.h>

#include <linux/tcp.h>
#include <netinet/ip.h>
#include <stdint.h>

struct __attribute__((packed)) pseudo_tcp {
  uint32_t source_addr;
  uint32_t dest_addr;
  uint8_t placeholder; // alwats zero
  uint8_t protocol;    // 6, tcp
  uint16_t lenght;     // tcp header+data in bytes
};

void build_syn_packet(int dst_ip, unsigned short dst_port, char *buff,
                      uint32_t local_ip);

#endif