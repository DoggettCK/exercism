#include "crypto_square.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static void get_dimensions(size_t stripped_len, size_t *rows, size_t *cols) {
  for (size_t c = 1; c <= stripped_len; c++) {
    if (c * c >= stripped_len) {
      *cols = c;
      break;
    }
  }

  if (*cols * (*cols - 1) >= stripped_len) {
    *rows = *cols - 1;
  } else {
    *rows = *cols;
  }
}

char *ciphertext(const char *input) {
  if (!input || strlen(input) == 0) {
    return calloc(1, 1); // empty string
  }

  size_t len = strlen(input);
  char *stripped_input = calloc(len + 1, 1);

  if (!stripped_input) {
    return NULL;
  }

  size_t j = 0;

  for (const char *c = input; *c; c++) {
    if (isalnum((unsigned char)*c)) {
      stripped_input[j++] = tolower((unsigned char)*c);
    }
  }

  size_t stripped_len = strlen(stripped_input);

  if (stripped_len == 0) {
    free(stripped_input);
    return calloc(1, 1);
  }

  size_t rows, cols;
  get_dimensions(stripped_len, &rows, &cols);

  size_t result_len = cols * (rows + 1) - 1;
  char *result = malloc(result_len + 1);

  if (!result) {
    free(stripped_input);
    return NULL;
  }

  memset(result, ' ', result_len);
  result[result_len] = '\0';

  size_t n = 0;

  for (size_t col = 0; col < cols; col++) {
    if (n > 0) {
      result[n++] = ' ';
    }
    for (size_t row = 0; row < rows; row++) {
      size_t index = row * cols + col;
      if (index < stripped_len) {
        result[n++] = stripped_input[index];
      } else {
        result[n++] = ' ';
      }
    }
  }

  result[n] = '\0';

  free(stripped_input);
  return result;
}
