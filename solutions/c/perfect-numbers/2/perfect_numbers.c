#include "perfect_numbers.h"
#include <stdint.h>

static int64_t aliquot_sum(int64_t n) {
  if (n == 1) {
    return 0;
  }
  // 1 is a proper divisor of all n > 1. Using int64_t to avoid overflow for
  // large n.
  int64_t sum = 1;

  for (int64_t d = 2; d * d <= n; d++) {
    if (n % d == 0) {
      sum += d;
      int64_t pair = n / d;
      if (pair != d) {
        sum += pair;
      }
    }
  }

  return sum;
}

kind classify_number(int number) {
  if (number <= 0) {
    return ERROR;
  }

  int64_t aliquot = aliquot_sum(number);

  if (aliquot > number) {
    return ABUNDANT_NUMBER;
  }

  if (aliquot < number) {
    return DEFICIENT_NUMBER;
  }

  return PERFECT_NUMBER;
}
