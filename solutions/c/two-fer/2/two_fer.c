#include "two_fer.h"
#include <stdio.h>

#define TWO_FER_BUFFER_SIZE 100

void two_fer(char *buffer, const char *name) {
  if (NULL == name || name[0] == '\0')
    name = "you";

  snprintf(buffer, TWO_FER_BUFFER_SIZE, "One for %s, one for me.", name);
}
