#include "reverse_string.h"
#include <stdlib.h>
#include <string.h>

char *reverse(const char *value) {
  if (!value) {
    return NULL;
  }
  size_t length = strlen(value);
  char *reversed = malloc(length + 1);

  if (!reversed) {
    return NULL;
  }

  for (size_t i = 0; i < length; i++) {
    reversed[i] = value[length - 1 - i];
  }
  reversed[length] = '\0';

  return reversed;
}
