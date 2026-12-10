#include "sieve.h"

namespace sieve {

std::vector<int> primes(int limit) {
  if (limit < 2) {
    return {};
  }

  std::vector<bool> composite(limit + 1, false);
  std::vector<int> result;

  for (int num = 2; num <= limit; ++num) {
    if (composite[num]) {
      continue;
    }

    result.push_back(num);

    if (num > limit / num) {
      continue;
    }

    for (int multiple = num * num; multiple <= limit; multiple += num) {
      composite[multiple] = true;
    }
  }

  return result;
}

} // namespace sieve
