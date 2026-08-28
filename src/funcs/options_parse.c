
#include "options_parse.h"
#include <stdio.h>
#include "stdlib.h"

struct ports parse_p(char *optarg) {

  char start_port_str[10];
  char end_port_str[10];
  unsigned short counter_start = 0;
  unsigned short counter_end = 0;
  for (unsigned short i = 0; optarg[i] != '-'; i++) {
    start_port_str[i] = optarg[i];
    counter_start++;
  }
  start_port_str[counter_start] = '\0';
  for (unsigned short i = counter_start + 1; optarg[i] != '\0'; i++) {
    end_port_str[i - (counter_start + 1)] = optarg[i];
    counter_end++;
  }
  struct ports ports;

  end_port_str[counter_end] = '\0';
  ports.start_port = atoi (start_port_str);
  ports.end_port = atoi(end_port_str);
  return ports;
}