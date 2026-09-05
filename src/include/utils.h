#ifndef UTILS
#define UTILS
int get_local_ip(unsigned int dst_ip);
double get_time(void);
unsigned short *make_rand_array(unsigned short start_port,
                                unsigned short end_port, unsigned short *arr);
#endif