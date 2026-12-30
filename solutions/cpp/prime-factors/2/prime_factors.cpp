#include "prime_factors.h"

namespace prime_factors {

std::vector<long long> of(long long n) {
  std::vector<long long> factors;

  auto extract = [&](long long divisor) {
    while (n % divisor == 0) {
      factors.push_back(divisor);
      n /= divisor;
    }
  };

  extract(2);

  for (long long divisor = 3; divisor <= n / divisor; divisor += 2) {
    extract(divisor);
  }

  if (n > 1) {
    factors.push_back(n);
  }

  return factors;
}

} // namespace prime_factors
