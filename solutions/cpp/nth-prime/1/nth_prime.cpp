#include "nth_prime.h"

#include <stdexcept>

namespace nth_prime {

static bool is_prime(uint32_t candidate) {
  if (candidate < 2) {
    return false;
  }

  if (candidate % 2 == 0) {
    return candidate == 2;
  }

  for (uint32_t divisor = 3; divisor <= candidate / divisor; divisor += 2) {
    if (candidate % divisor == 0) {
      return false;
    }
  }

  return true;
}

uint32_t nth(uint32_t n) {
  if (n == 0) {
    throw std::domain_error("There is no zeroth prime");
  }

  uint32_t candidate = 1;

  while (n > 0) {
    candidate++;
    if (is_prime(candidate)) {
      n--;
    }
  }

  return candidate;
}

} // namespace nth_prime
