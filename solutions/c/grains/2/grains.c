#include "grains.h"

#define BOARD_SQUARES 64

uint64_t square(uint8_t index) {
  if (index < 1 || index > BOARD_SQUARES) {
    return 0;
  }
  return (uint64_t)1 << (index - 1);
}

uint64_t total(void) { return UINT64_MAX; }
