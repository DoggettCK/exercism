#include "square_root.h"

uint32_t square_root(uint32_t n) {
  uint32_t low = 0;
  uint32_t high = n < UINT16_MAX ? n : UINT16_MAX;

  // Binary search for the integer square root
  while (low <= high) {
    uint32_t mid = low + (high - low) / 2;
    uint32_t mid_squared = mid * mid;

    if (mid_squared == n) {
      return mid;
    }

    if (mid_squared < n) {
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  return high;
}
