#include "sieve.h"

namespace sieve {

std::vector<int> primes(int limit) {
  std::vector<bool> composite(limit + 1, false);
  std::vector<int> primes;

  for (int num = 2; num <= limit; ++num) {
    if (composite[num]) {
      continue;
    }

    primes.push_back(num);
    for (int multiple = num * 2; multiple <= limit; multiple += num) {
      composite[multiple] = true;
    }
  }

  return primes;
}

} // namespace sieve
