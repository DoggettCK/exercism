#include "run_length_encoding.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *encode(const char *text) {
  if (!text) {
    return NULL;
  }

  // encoded length can't exceed input length
  char *encoded = malloc(strlen(text) + 1);

  if (!encoded) {
    return NULL;
  }

  char *out = encoded;
  const char *p = text;

  while (*p) {
    const char *run_end = p;

    while (*run_end == *p) {
      run_end++;
    }

    size_t count = run_end - p;

    if (count > 1) {
      out += sprintf(out, "%zu", count);
    }

    *out++ = *p;

    p = run_end;
  }

  *out = '\0';

  return encoded;
}

static bool next_run(const char **p, size_t *count, char *ch) {
  const char *s = *p;
  *count = 1;

  if (isdigit((unsigned char)*s)) {
    char *end;
    *count = strtoul(s, &end, 10);
    s = end;
  }

  if (!*s) {
    return false;
  }

  *ch = *s;
  *p = s + 1;

  return true;
}

char *decode(const char *data) {
  if (!data) {
    return NULL;
  }

  size_t count, len = 0;
  char ch;

  for (const char *p = data; next_run(&p, &count, &ch);) {
    len += count;
  }

  char *decoded = malloc(len + 1);

  if (!decoded) {
    return NULL;
  }

  char *out = decoded;

  for (const char *p = data; next_run(&p, &count, &ch);) {
    memset(out, ch, count);
    out += count;
  }

  *out = '\0';

  return decoded;
}
