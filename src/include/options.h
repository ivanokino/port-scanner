#ifndef OPTIONS
#define OPTONS
struct ports {
  int start_port;
  int end_port;
};

struct ports parse_p(char *optarg);

#endif