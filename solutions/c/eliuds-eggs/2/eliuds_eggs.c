#include "eliuds_eggs.h"

const unsigned int BITS_SET[] = {0, 1, 1, 2, 1, 2, 2, 3,
                                 1, 2, 2, 3, 2, 3, 3, 4};

unsigned int egg_count(unsigned int n) {
  unsigned int count = 0;
  while (n > 0) {
    count += BITS_SET[n & 0xF];
    n >>= 4;
  }
  return count;
}
