#include "grains.h"
#include "test-framework/unity_internals.h"

uint64_t square(uint8_t index) {
  if (index == 0 || index > 64) {
    return 0;
  }
  return 1ull << (index - 1);
}

uint64_t total(void) { return UINT64_MAX; }
