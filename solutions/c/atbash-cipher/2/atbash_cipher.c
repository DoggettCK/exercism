#include "atbash_cipher.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 5

static char atbash_char(unsigned char c) {
  if (isalpha(c)) {
    return 'a' + ('z' - tolower(c));
  }

  return (char)c;
}

static char *transcode(const char *input, size_t group_size) {
  if (!input) {
    return NULL;
  }

  size_t len = strlen(input);
  size_t max_spaces = group_size ? (len / group_size) : 0;

  char *output = malloc(len + max_spaces + 1);
  if (!output) {
    return NULL;
  }

  char *out = output;
  size_t written = 0;

  for (const char *p = input; *p; ++p) {
    unsigned char c = (unsigned char)*p;

    if (!isalnum(c)) {
      continue;
    }

    if (group_size && written > 0 && written % group_size == 0) {
      *out++ = ' ';
    }

    *out++ = atbash_char(c);
    ++written;
  }

  *out = '\0';
  return output;
}

char *atbash_encode(const char *input) { return transcode(input, CHUNK_SIZE); }

char *atbash_decode(const char *input) { return transcode(input, 0); }
