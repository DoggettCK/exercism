#include "perfect_numbers.h"
#include <stdint.h>

int64_t aliquot_sum(int64_t n) {
  if (n == 1)
    return 0;

  int64_t sum = 1;
  int64_t d = 2;
  while (d * d <= n) {
    if (n % d != 0) {
      d += 1;
      continue;
    }
    sum += d;
    int64_t pair = n / d;
    if (pair != d)
      sum += pair;

    d += 1;
  }

  return sum;
}

kind classify_number(int number) {
  if (number <= 0)
    return ERROR;

  int64_t aliquot = aliquot_sum(number);

  if (aliquot == number) {
    return PERFECT_NUMBER;
  }

  return (aliquot < number) ? DEFICIENT_NUMBER : ABUNDANT_NUMBER;
}
