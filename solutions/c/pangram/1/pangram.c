#include "pangram.h"
#include <stdlib.h>

bool is_pangram(const char *sentence) {
  if (NULL == sentence) {
    return false;
  }

  bool letters[26] = {false};
  for (const char *p = sentence; *p != '\0'; p++) {
    char c = *p;
    if (c >= 'A' && c <= 'Z') {
      letters[c - 'A'] = true;
    } else if (c >= 'a' && c <= 'z') {
      letters[c - 'a'] = true;
    }
  }

  for (int i = 0; i < 26; i++) {
    if (!letters[i]) {
      return false;
    }
  }
  return true;
}
