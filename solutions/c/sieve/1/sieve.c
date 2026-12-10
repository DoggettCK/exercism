#include "sieve.h"
#include <string.h>

uint32_t sieve(uint32_t limit, uint32_t *primes, size_t max_primes) {
  int sieve[limit + 1];
  memset(sieve, 0, sizeof(sieve));

  size_t count = 0;

  for (size_t i = 2; i <= limit; i++) {
    if (sieve[i] == 0) {
      if (count < max_primes) {
        primes[count++] = i;
      } else {
        break;
      }
      for (size_t j = i * i; j <= limit; j += i) {
        sieve[j] = 1;
      }
    }
  }

  return count;
}
