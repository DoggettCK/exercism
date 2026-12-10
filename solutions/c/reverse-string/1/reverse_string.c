#include "reverse_string.h"
#include <stdlib.h>
#include <string.h>

char *reverse(const char *value) {
  size_t length = strlen(value);
  char *reversed = calloc(length + 1, sizeof *reversed);

  if (!reversed) {
    return NULL;
  }

  for (size_t i = 0; i < length; i++) {
    reversed[i] = value[length - 1 - i];
  }

  return reversed;
}
