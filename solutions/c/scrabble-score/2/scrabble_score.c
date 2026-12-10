#include "scrabble_score.h"
#include <ctype.h>

static const unsigned int letter_scores[26] = {
    1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,  // a-m
    1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10, // n-z
};

unsigned int score(const char *word) {
  int total = 0;
  for (const char *c = word; *c; c++) {
    unsigned char ch = (unsigned char)*c;
    if (isalpha(ch)) {
      total += letter_scores[tolower(*c) - 'a'];
    }
  }
  return total;
}
