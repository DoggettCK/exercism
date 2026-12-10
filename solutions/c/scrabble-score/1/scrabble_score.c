#include "scrabble_score.h"
#include <ctype.h>

unsigned int score(const char *word) {
  int score = 0;
  for (const char *c = word; *c; c++) {
    switch (tolower(*c)) {
    case 'a':
    case 'e':
    case 'i':
    case 'o':
    case 'u':
    case 'l':
    case 'n':
    case 'r':
    case 's':
    case 't':
      score += 1;
      break;
    case 'd':
    case 'g':
      score += 2;
      break;
    case 'b':
    case 'c':
    case 'm':
    case 'p':
      score += 3;
      break;
    case 'f':
    case 'h':
    case 'v':
    case 'w':
    case 'y':
      score += 4;
      break;
    case 'k':
      score += 5;
      break;
    case 'j':
    case 'x':
      score += 8;
      break;
    case 'q':
    case 'z':
      score += 10;
      break;
    default:
      break;
    }
  }
  return score;
}
