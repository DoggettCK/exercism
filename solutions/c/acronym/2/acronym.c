#include "acronym.h"
#include <ctype.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

static bool is_word_start(const char *phrase, const char *c) {
  if (!isalpha((unsigned char)*c)) {
    return false;
  }

  if (c == phrase) {
    return true;
  }

  unsigned char prev = (unsigned char)c[-1];

  return !isalpha(prev) && prev != '\'';
}

char *abbreviate(const char *phrase) {
  if (!phrase) {
    return NULL;
  }

  size_t length = 0;

  for (const char *c = phrase; *c; c++) {
    if (is_word_start(phrase, c)) {
      length++;
    }
  }

  if (length == 0) {
    return NULL;
  }

  char *acronym = calloc(length + 1, 1);

  if (!acronym) {
    return NULL;
  }

  size_t i = 0;

  for (const char *c = phrase; *c; c++) {
    if (is_word_start(phrase, c)) {
      acronym[i++] = toupper((unsigned char)*c);
    }
  }

  return acronym;
}
