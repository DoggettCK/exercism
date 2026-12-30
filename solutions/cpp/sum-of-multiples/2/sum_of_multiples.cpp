#include "sum_of_multiples.h"

#include <numeric>
#include <unordered_set>

namespace sum_of_multiples {

int to(const std::vector<int> &factors, int limit) {
  std::unordered_set<int> multiples;

  for (int factor : factors) {
    if (factor <= 0) {
      continue;
    }

    for (int m = factor; m < limit; m += factor) {
      multiples.insert(m);
    }
  }

  return std::accumulate(multiples.begin(), multiples.end(), 0);
}

} // namespace sum_of_multiples
