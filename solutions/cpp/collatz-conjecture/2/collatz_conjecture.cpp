#include "collatz_conjecture.h"

#include <cstdint>
#include <stdexcept>

namespace collatz_conjecture {

int steps(int n) {
  if (n <= 0) {
    throw std::domain_error("Input must be a positive integer");
  }

  std::int64_t value = n;
  int count = 0;

  while (value != 1) {
    value = (value % 2 == 0) ? value / 2 : 3 * value + 1;
    ++count;
  }

  return count;
}

} // namespace collatz_conjecture
