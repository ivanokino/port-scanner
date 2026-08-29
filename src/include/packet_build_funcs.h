#ifndef PACK_BUILD
#define PACK_BUILD

#include <netinet/ip.h>
#define IP_DF 0x4000

#include "get_utils.h"
#include <arpa/inet.h>
#include <linux/tcp.h>
#include <netinet/in.h>
void build_syn_packet(char *dst_ip, unsigned short dst_port, char *buff, uint32_t local_ip);
#endif