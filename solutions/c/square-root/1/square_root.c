#include "square_root.h"

uint32_t square_root(uint32_t n) {
  uint32_t low = 0;
  uint32_t high = n;
  uint32_t mid;

  // Binary search for the integer square root
  while (low <= high) {
    mid = low + (high - low) / 2;
    uint32_t mid_squared = mid * mid;

    if (mid_squared == n) {
      return mid;
    } else if (mid_squared < n) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return high;
}
