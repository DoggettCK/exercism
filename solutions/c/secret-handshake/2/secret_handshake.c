#include "secret_handshake.h"
#include <stdlib.h>

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))
#define REVERSE_FLAG 0x10

static const char *const ACTIONS[] = {
    "wink",
    "double blink",
    "close your eyes",
    "jump",
};

const char **commands(size_t number) {
  const size_t n = ARRAY_LEN(ACTIONS);
  const char **result = calloc(n, sizeof(*result));

  if (!result) {
    return NULL;
  }

  size_t count = 0;

  for (size_t i = 0; i < n; i++) {
    size_t bit = (number & REVERSE_FLAG) ? n - 1 - i : i;

    if (number & ((size_t)1 << bit)) {
      result[count++] = ACTIONS[bit];
    }
  }

  return result;
}
