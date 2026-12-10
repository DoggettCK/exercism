#include "prime_factors.h"

size_t find_factors(uint64_t n, uint64_t factors[static MAXFACTORS]) {
  size_t count = 0;
  uint64_t candidate = 2;
  while (n > 1) {
    while (n % candidate == 0) {
      n /= candidate;
      factors[count++] = candidate;
    }

    if (candidate * candidate > n) {
      if (n > 1) {
        factors[count++] = n;
      }
      break;
    }

    candidate++;
  }
  return count;
}
