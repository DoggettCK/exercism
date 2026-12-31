#include "prime_factors.h"

namespace prime_factors {

std::vector<long long> of(long long n) {
  std::vector<long long> factors;

  for (long long divisor = 2; divisor * divisor <= n; ++divisor) {
    while (n % divisor == 0) {
      factors.push_back(divisor);
      n /= divisor;
    }
  }

  if (n > 1) {
    factors.push_back(n);
  }

  return factors;
}

} // namespace prime_factors
