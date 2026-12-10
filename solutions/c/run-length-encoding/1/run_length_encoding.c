#include "run_length_encoding.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void cat_encoded(char *encoded, char last_char, int count) {
  if (count > 1) {
    char count_str[12];
    snprintf(count_str, sizeof(count_str), "%d", count);
    strcat(encoded, count_str);
  }

  strncat(encoded, &last_char, 1);
}

char *encode(const char *text) {
  if (!text) {
    return NULL;
  }

  char *encoded = calloc(strlen(text) + 1, 1);

  if (!encoded) {
    return NULL;
  }

  int count = 0;
  char last_char = '\0';

  for (const char *c = text; *c; c++) {
    if (*c == last_char) {
      count++;
      continue;
    }

    cat_encoded(encoded, last_char, count);

    last_char = *c;
    count = 1;
  }

  // Handle the last character sequence after null terminator hit
  cat_encoded(encoded, last_char, count);

  return encoded;
}

char *decode(const char *data) {
  long space_needed = 0;
  char *end;

  for (const char *c = data; *c;) {
    if (!isdigit((unsigned char)*c)) {
      space_needed++;
      c++;
      continue;
    }

    long n = strtol(c, &end, 10);

    space_needed += n;
    c = end;

    if (*c) {
      c++;
    }
  }
  char *decoded = calloc(space_needed + 1, 1);

  if (!decoded) {
    return NULL;
  }

  for (const char *c = data; *c;) {
    if (!isdigit((unsigned char)*c)) {
      strncat(decoded, c, 1);
      c++;
      continue;
    }

    long n = strtol(c, &end, 10);
    c = end;

    if (*c) {
      for (long i = 0; i < n; i++) {
        strncat(decoded, c, 1);
      }
      c++;
    }
  }
  return decoded;
}
