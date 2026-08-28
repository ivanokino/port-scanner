#ifndef OPTPARSE
#define OPTPARSE
struct ports{
    unsigned int start_port;
    unsigned int end_port;
};


struct ports parse_p(char* optarg);




#endif