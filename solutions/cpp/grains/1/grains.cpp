#include "grains.h"
#include <limits>
#include <stdexcept>

namespace grains {

unsigned long long square(int n) {
  if (n < 1 || n > 64) {
    throw std::out_of_range("Square number must be between 1 and 64");
  }
  return 1ULL << (n - 1);
}

unsigned long long total() {
  return std::numeric_limits<unsigned long long>::max();
}
} // namespace grains
