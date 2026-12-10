#include "rail_fence_cipher.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int rail_index(size_t i, size_t rails) {
  if (rails < 2) {
    return 0;
  }

  int last = (int)rails - 1;
  int period = 2 * last;
  return last - abs((int)(i % period) - last);
}

char *encode(char *text, size_t rails) {
  if (rails < 2) {
    return text;
  }

  size_t len = strlen(text);
  char *encoded = calloc(1, len + 1);

  if (!encoded) {
    return NULL;
  }

  for (size_t rail = 0; rail < rails; rail++) {
    for (size_t i = 0; i < len; i++) {
      if (rail_index(i, rails) == (int)rail) {
        strncat(encoded, &text[i], 1);
      }
    }
  }

  return encoded;
}

char *decode(char *ciphertext, size_t rails) {
  if (rails < 2) {
    return ciphertext;
  }

  size_t len = strlen(ciphertext);
  char *decoded = calloc(1, len + 1);

  if (!decoded) {
    return NULL;
  }

  int pos = 0;
  for (size_t rail = 0; rail < rails; rail++) {
    for (size_t i = 0; i < len; i++) {
      if (rail_index(i, rails) == (int)rail) {
        decoded[i] = ciphertext[pos++];
      }
    }
  }

  return decoded;
}
