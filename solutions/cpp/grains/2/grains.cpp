#include "grains.h"

#include <limits>
#include <stdexcept>
#include <string>

namespace grains {
namespace {
constexpr int board_size = 64;
}

unsigned long long square(int n) {
  if (n < 1 || n > board_size) {
    throw std::out_of_range("Square number must be between 1 and " +
                            std::to_string(board_size));
  }
  return std::uint64_t{1} << (n - 1);
}

// Sum of 2^0 + 2^1 + ... + 2^63 = 2^64 - 1 (every bit set)
unsigned long long total() {
  return std::numeric_limits<unsigned long long>::max();
}
} // namespace grains
