#include "acronym.h"
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

char *abbreviate(const char *phrase) {
  if (!phrase) {
    return NULL;
  }

  size_t length = 0;

  for (const char *c = phrase; *c; c++) {
    if (isalpha(*c) && (c == phrase || !isalpha(*(c - 1)))) {
      length++;
    }
  }

  if (length == 0) {
    return NULL;
  }

  char *acronym = calloc(length + 1, sizeof(char));

  if (!acronym) {
    return NULL;
  }

  size_t i = 0;

  for (const char *c = phrase; *c; c++) {
    if (isalpha(*c) &&
        (c == phrase || (!isalpha(*(c - 1)) && (*(c - 1)) != '\''))) {
      acronym[i++] = toupper(*c);
    }
  }

  return acronym;
}
