

#include <stdlib.h>

unsigned short *make_rand_array(unsigned short start_port,
                                unsigned short end_port, unsigned short *arr) {

  int rand_num = 0;

  unsigned short buff = 0;

  for (int i = start_port; i <= end_port; i++) {
    arr[i] = i;
  }

  for (int i = end_port; i > start_port; i--) {
    rand_num = rand() % (i - start_port + 1) + start_port;
    buff = arr[i];
    arr[i] = arr[rand_num];
    arr[rand_num] = buff;
  }
  return arr;
}