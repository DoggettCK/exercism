#include "rotational_cipher.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26

static char rotate_char(unsigned char c, int shift) {
  if (!isalpha(c)) {
    return (char)c;
  }
  char base = isupper(c) ? 'A' : 'a';
  return (char)((c - base + shift) % ALPHABET_SIZE + base);
}

char *rotate(const char *text, int shift_key) {
  if (!text) {
    return NULL;
  }

  size_t length = strlen(text);
  char *rotated = malloc(length + 1);

  if (!rotated) {
    return NULL;
  }

  int shift = ((shift_key % ALPHABET_SIZE) + ALPHABET_SIZE) % ALPHABET_SIZE;

  for (size_t i = 0; i < length; i++) {
    rotated[i] = rotate_char((unsigned char)text[i], shift);
  }

  rotated[length] = '\0';

  return rotated;
}
