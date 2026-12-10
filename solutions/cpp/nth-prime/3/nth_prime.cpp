#include "nth_prime.h"

#include <stdexcept>
#include <vector>

namespace nth_prime {

std::uint32_t nth(std::uint32_t n) {
  if (n == 0) {
    throw std::domain_error("There is no zeroth prime");
  }

  std::vector<std::uint32_t> primes{2};
  primes.reserve(n);

  for (std::uint32_t candidate = 3; primes.size() < n; candidate += 2) {
    bool prime = true;

    for (auto p : primes) {
      if (p > candidate / p) {
        break;
      }
      if (candidate % p == 0) {
        prime = false;
        break;
      }
    }

    if (prime) {
      primes.push_back(candidate);
    }
  }

  return primes[n - 1];
}

} // namespace nth_prime
