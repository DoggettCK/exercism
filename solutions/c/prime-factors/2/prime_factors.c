#include "prime_factors.h"

size_t find_factors(uint64_t n, uint64_t factors[static MAXFACTORS]) {
  size_t count = 0;

  for (uint64_t candidate = 2; candidate <= n / candidate; candidate++) {
    while (n % candidate == 0) {
      factors[count++] = candidate;
      n /= candidate;
    }
  }

  if (n > 1) {
    factors[count++] = n;
  }

  return count;
}
