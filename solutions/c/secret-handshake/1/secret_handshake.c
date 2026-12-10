#include "secret_handshake.h"
#include <stdlib.h>

#define REVERSE_FLAG 0x10

const char **commands(size_t number) {
  static const char *actions[] = {
      "wink",
      "double blink",
      "close your eyes",
      "jump",
  };
  const int actions_count = sizeof(actions) / sizeof(actions[0]);
  const char **result = calloc(4, sizeof(char *));

  if (!result) {
    return NULL;
  }

  size_t count = 0;

  for (size_t i = 0; i < actions_count; i++) {
    if (number & (1 << i)) {
      result[count++] = actions[i];
    }
  }

  if (number & REVERSE_FLAG) {
    for (size_t i = 0; i < count / 2; i++) {
      const char *temp = result[i];
      result[i] = result[count - 1 - i];
      result[count - 1 - i] = temp;
    }
  }

  return result;
}
