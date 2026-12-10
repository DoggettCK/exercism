#include "sum_of_multiples.h"
#include <stdbool.h>

static bool is_multiple_of_any(unsigned int n, const unsigned int *factors,
                               size_t number_of_factors) {
  for (size_t i = 0; i < number_of_factors; i++) {
    if (factors[i] != 0 && n % factors[i] == 0) {
      return true;
    }
  }

  return false;
}

unsigned int sum(const unsigned int *factors, const size_t number_of_factors,
                 const unsigned int limit) {
  unsigned int total = 0;

  for (unsigned int n = 1; n < limit; n++) {
    if (is_multiple_of_any(n, factors, number_of_factors)) {
      total += n;
    }
  }

  return total;
}
