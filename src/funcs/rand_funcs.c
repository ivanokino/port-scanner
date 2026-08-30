

#include <stdlib.h>

unsigned short *make_rand_array(unsigned short start_port,
                                unsigned short end_port, unsigned short *arr) {

  int rand_num = 0;

  unsigned short buff = 0;
  int count = end_port - start_port + 1;

  for (int i = 0; i <= count; i++) {
    arr[i] = start_port + i;
  }

  for (int i = count - 1; i > 0; i--) {
    rand_num = rand() % (i + 1);
    buff = arr[i];
    arr[i] = arr[rand_num];
    arr[rand_num] = buff;
  }
  return arr;
}