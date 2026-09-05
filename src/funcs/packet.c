#include <netinet/ip.h>
#include "packet.h"

static unsigned short calc_ip_checksum(struct iphdr *ip) {

  int ihl_len = ip->ihl * 4;
  int sum = 0;
  unsigned short *ptr = (unsigned short *)ip;
  while (ihl_len > 1) {
    sum += *ptr;
    ptr++;
    ihl_len -= 2;
  }
  // ipv4 len is always /4
  while ((sum >> 16) != 0) {
    sum = (sum & 0xffff) + (sum >> 16);
  }

  return (unsigned short)~sum;
}

static unsigned short calc_tcp_checksum(struct tcphdr *tcp, struct pseudo_tcp *pseudo,
                                 char *buff) {

  u_int16_t *ptr = (u_int16_t *)pseudo;
  int all_len = tcp->doff * 4;
  int sum = 0;

  for (int i = sizeof(struct pseudo_tcp); i > 1; i -= 2) {
    sum += *ptr;
    ptr++;
  }
  ptr = (unsigned short *)(buff + sizeof(struct iphdr));

  while (all_len > 1) {
    sum += *ptr;
    ptr++;
    all_len -= 2;
  }

  if (all_len == 1) { // data is uneven
    uint8_t *last_byte = (uint8_t *)ptr;
    sum += (uint16_t)(*last_byte);
  }
  while ((sum >> 16) != 0) {
    sum = (sum & 0xffff) + (sum >> 16);
  }

  return (unsigned short)~sum;
}

void build_syn_packet(int dst_ip, unsigned short dst_port, char *buff,
                      uint32_t local_ip) {

  struct pseudo_tcp pseudo = {0};
  struct iphdr *ip = (struct iphdr *)buff;
  struct tcphdr *tcp = (struct tcphdr *)(buff + sizeof(struct iphdr));

  ip->ihl = 5;     // ip head length dont need htons cuz 1 bite
  ip->version = 4; // dont need htons cuz 1 bites
  ip->tos = 16;    // low delay
  ip->tot_len = htons(sizeof(struct iphdr) + sizeof(struct tcphdr));
  ip->id = 0;                  // dont need cuz only 1 pockets
  ip->frag_off = htons(IP_DF); // flags + frag offset
  ip->ttl = 64;                // count of routers what he can jump from
  ip->protocol = IPPROTO_TCP;
  ip->check = 0;
  ip->saddr = local_ip;
  ip->daddr = dst_ip;

  // PSEUDO TCP
  pseudo.source_addr = local_ip;
  pseudo.dest_addr = ip->daddr;

  ip->check = calc_ip_checksum(ip);

  pseudo.protocol = 6;
  pseudo.lenght = htons(sizeof(struct tcphdr));
  pseudo.placeholder = 0;

  tcp->source = htons((unsigned short)8080);
  tcp->dest = htons((unsigned short)dst_port);
  tcp->seq = htonl((unsigned int)2374); // rand
  tcp->ack_seq = 0;
  tcp->doff = 5; // len /4, count of 32bit segs
  tcp->res1 = 0;
  tcp->syn = 1; // TH_SYN
  tcp->window = htons(2000);
  tcp->check = 0;

  tcp->urg_ptr = 0; // pointer on a urgent data

  tcp->check = calc_tcp_checksum(tcp, (struct pseudo_tcp *)&pseudo, buff);
}