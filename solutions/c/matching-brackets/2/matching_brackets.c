#include "matching_brackets.h"
#include <stdlib.h>
#include <string.h>

static char closer_for(char c) {
  switch (c) {
  case '(':
    return ')';
  case '[':
    return ']';
  case '{':
    return '}';
  default:
    return 0;
  }
}

static bool is_closer(char c) { return c == ')' || c == ']' || c == '}'; }

bool is_paired(const char *input) {
  char *stack = calloc(strlen(input) + 1, 1);

  if (!stack) {
    return false;
  }

  size_t depth = 0;
  bool valid = true;

  for (const char *c = input; *c && valid; c++) {
    char closer = closer_for(*c);

    if (closer) {
      stack[depth++] = closer;
      continue;
    }

    if (is_closer(*c)) {
      valid = depth > 0 && stack[--depth] == *c;
    }
  }

  free(stack);
  return valid && depth == 0;
}
