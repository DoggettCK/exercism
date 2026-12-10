#include "isogram.h"
#include <ctype.h>
#include <stdint.h>

bool is_isogram(const char phrase[]) {
  if (!phrase) {
    return false;
  }
  uint32_t seen = 0;

  for (const unsigned char *c = (const unsigned char *)phrase; *c; ++c) {
    char lower = tolower(*c);

    if (lower < 'a' || lower > 'z') {
      continue;
    }
    uint32_t bit = 1u << (lower - 'a');

    if (seen & bit) {
      return false;
    }

    seen |= bit;
  }

  return true;
}
