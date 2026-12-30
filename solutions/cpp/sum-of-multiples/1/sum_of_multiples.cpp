#include "sum_of_multiples.h"

#include <set>

namespace sum_of_multiples {

int to(const std::vector<int> &factors, int limit) {
  std::set<int> unique_multiples;

  for (const auto &factor : factors) {
    if (factor == 0) {
      continue;
    }

    for (int multiple = factor; multiple < limit; multiple += factor) {
      unique_multiples.insert(multiple);
    }
  }

  int sum = 0;

  for (const auto &multiple : unique_multiples) {
    sum += multiple;
  }

  return sum;
}

} // namespace sum_of_multiples
