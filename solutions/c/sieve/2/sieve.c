#include "sieve.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

uint32_t sieve(uint32_t limit, uint32_t *primes, size_t max_primes) {
  bool *composite = calloc((size_t)limit + 1, sizeof *composite);
  if (!composite) {
    return 0;
  }

  uint32_t count = 0;
  for (uint32_t i = 2; i <= limit && count < max_primes; i++) {
    if (composite[i]) {
      continue;
    }
    primes[count++] = (uint32_t)i;
    for (uint64_t j = i * i; j <= limit; j += i) {
      composite[j] = true;
    }
  }

  free(composite);
  return count;
}
