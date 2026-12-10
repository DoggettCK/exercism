#include "isogram.h"
#include <ctype.h>

bool is_isogram(const char phrase[]) {
  if (!phrase) {
    return false;
  }

  bool seen[26] = {false};

  for (const unsigned char *c = (const unsigned char *)phrase; *c; ++c) {
    char lower = tolower(*c);

    if (lower < 'a' || lower > 'z') {
      continue;
    }

    if (seen[lower - 'a']) {
      return false;
    }

    seen[lower - 'a'] = true;
  }

  return true;
}
