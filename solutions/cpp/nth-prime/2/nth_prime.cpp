#include "nth_prime.h"

#include <stdexcept>

namespace nth_prime {

static bool is_prime(std::uint32_t candidate) {
  if (candidate < 2) {
    return false;
  }

  if (candidate % 2 == 0) {
    return candidate == 2;
  }

  for (std::uint32_t divisor = 3; divisor <= candidate / divisor;
       divisor += 2) {
    if (candidate % divisor == 0) {
      return false;
    }
  }

  return true;
}

std::uint32_t nth(std::uint32_t n) {
  if (n == 0) {
    throw std::domain_error("There is no zeroth prime");
  }
  if (n == 1) {
    return 2;
  }

  std::uint32_t candidate = 1;
  std::uint32_t count = 1; // already counted 2

  while (count < n) {
    candidate += 2;
    if (is_prime(candidate)) {
      ++count;
    }
  }

  return candidate;
}

} // namespace nth_prime
