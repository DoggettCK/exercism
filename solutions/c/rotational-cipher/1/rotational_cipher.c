#include "rotational_cipher.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

char *rotate(const char *text, int shift_key) {
  if (!text) {
    return NULL;
  }

  size_t length = strlen(text);
  char *rotated = malloc(length + 1);

  if (!rotated) {
    return NULL;
  }

  for (size_t i = 0; i < length; i++) {
    char c = text[i];
    if (!isalpha(c)) {
      rotated[i] = c;
      continue;
    }
    if (isupper(c)) {
      rotated[i] = ((c - 'A' + shift_key) % 26) + 'A';
    } else {
      rotated[i] = ((c - 'a' + shift_key) % 26) + 'a';
    }
  }

  rotated[length] = '\0';

  return rotated;
}
