#include "crypto_square.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char *ciphertext(const char *input) {
  if (!input) {
    return calloc(1, 1); // empty string
  }

  size_t len = 0;

  for (const char *c = input; *c; c++) {
    if (isalnum((unsigned char)*c)) {
      len++;
    }
  }

  if (len == 0) {
    return calloc(1, 1);
  }

  size_t cols = 1;

  while (cols * cols < len) {
    cols++;
  }

  size_t rows = (len + cols - 1) / cols; // ceil(len / cols)

  size_t out_len = cols * (rows + 1) - 1;
  char *out = malloc(out_len + 1);

  if (!out) {
    return NULL;
  }

  memset(out, ' ', out_len);
  out[out_len] = '\0';

  size_t i = 0;

  for (const char *c = input; *c; c++) {
    if (!isalnum((unsigned char)*c)) {
      continue;
    }
    size_t row = i / cols;
    size_t col = i % cols;
    out[col * (rows + 1) + row] = tolower((unsigned char)*c);
    i++;
  }

  return out;
}
