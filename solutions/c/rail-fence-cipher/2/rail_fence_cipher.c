#include "rail_fence_cipher.h"
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static size_t rail_of(size_t i, size_t rails) {
  if (rails < 2) {
    return 0;
  }

  int period = 2 * (rails - 1);
  size_t k = i % period;

  return k < rails ? k : period - k;
}

static char *transpose(const char *in, size_t rails, bool decoding) {
  size_t len = strlen(in);
  char *out = calloc(len + 1, 1);
  if (!out) {
    return NULL;
  }

  size_t pos = 0;
  for (size_t rail = 0; rail < rails; rail++) {
    for (size_t i = 0; i < len; i++) {
      if (rail_of(i, rails) != rail) {
        continue;
      }
      if (decoding) {
        out[i] = in[pos++];
      } else {
        out[pos++] = in[i];
      }
    }
  }

  return out;
}

char *encode(char *text, size_t rails) { return transpose(text, rails, false); }

char *decode(char *ciphertext, size_t rails) {
  return transpose(ciphertext, rails, true);
}
