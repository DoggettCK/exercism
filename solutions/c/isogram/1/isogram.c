#include "isogram.h"
#include <ctype.h>

bool is_isogram(const char phrase[]) {
  if (!phrase) {
    return false;
  }

  bool seen[26] = {false};

  for (const char *c = phrase; *c; ++c) {
    char lower = tolower(*c);

    if (lower < 'a' || lower > 'z') {
      continue;
    }

    int index = lower - 'a';

    if (seen[index]) {
      return false;
    }

    seen[index] = true;
  }

  return true;
}
