#include "pangram.h"
#include <ctype.h>
#include <stdint.h>

#define ALPHABET_SIZE 26
#define ALL_LETTERS ((UINT32_C(1) << ALPHABET_SIZE) - 1)

bool is_pangram(const char *sentence) {
  if (!sentence) {
    return false;
  }

  uint32_t letters_seen = 0;
  for (const char *p = sentence; *p; ++p) {
    unsigned char c = (unsigned char)*p;
    if (isalpha(c)) {
      letters_seen |= UINT32_C(1) << (tolower(c) - 'a');
      if (letters_seen == ALL_LETTERS) {
        return true;
      }
    }
  }
  return false;
}
