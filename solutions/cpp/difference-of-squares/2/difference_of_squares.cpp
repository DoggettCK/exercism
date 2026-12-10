#include "difference_of_squares.h"

namespace difference_of_squares {

std::int64_t square_of_sum(int n) {
  std::int64_t m = n;
  std::int64_t sum = m * (m + 1) / 2;

  return sum * sum;
}

std::int64_t sum_of_squares(int n) {
  std::int64_t m = n;

  return m * (m + 1) * (2 * m + 1) / 6;
}

std::int64_t difference(int n) { return square_of_sum(n) - sum_of_squares(n); }

} // namespace difference_of_squares
