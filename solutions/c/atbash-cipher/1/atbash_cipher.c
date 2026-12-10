#include "atbash_cipher.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK_SIZE 5

char *atbash_encode(const char *input) {
  if (!input) {
    return NULL;
  }

  int required_length = strlen(input);
  required_length += required_length / CHUNK_SIZE + 1;

  char *encoded = malloc(required_length);

  if (!encoded) {
    return NULL;
  }

  int index = 0;
  int chunk_counter = 0;

  for (int i = 0; input[i] != '\0'; i++) {
    char c = input[i];

    if (isalpha(c)) {
      c = tolower(c);
      c = 'a' + ('z' - c);
    } else if (isdigit(c)) {
      // digits remain unchanged
    } else {
      continue;
    }

    encoded[index++] = c;
    chunk_counter++;

    if (chunk_counter == CHUNK_SIZE) {
      encoded[index++] = ' ';
      chunk_counter = 0;
    }
  }

  // Remove trailing space if present
  if (index > 0 && encoded[index - 1] == ' ') {
    index--;
  }

  encoded[index] = '\0'; // Null-terminate the string
  return encoded;
}

char *atbash_decode(const char *input) {
  if (!input) {
    return NULL;
  }
  char *output = malloc(strlen(input) + 1);

  if (!output) {
    return NULL;
  }

  int write_index = 0;

  for (int read_index = 0; input[read_index] != '\0'; read_index++) {
    char c = input[read_index];

    if (isalpha(c)) {
      c = tolower(c);
      c = 'a' + ('z' - c);
      output[write_index++] = c;
    } else if (isdigit(c)) {
      output[write_index++] = c;
    }
  }

  output[write_index] = '\0';

  return output;
}
