#include "nth_prime.h"
#include <stdbool.h>

uint32_t nth(uint32_t n) {
  if (n == 0) {
    return 0;
  }

  uint32_t count = 0;
  uint32_t candidate = 1;

  while (count < n) {
    candidate++;
    bool is_prime = true;

    for (uint32_t i = 2; i * i <= candidate; i++) {
      if (candidate % i == 0) {
        is_prime = false;
        break;
      }
    }

    if (is_prime) {
      count++;
    }
  }

  return candidate;
}
