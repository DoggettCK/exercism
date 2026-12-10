#include "matching_brackets.h"
#include <stdlib.h>
#include <string.h>

bool is_paired(const char *input) {
  char *stack = calloc(strlen(input) + 1, 1);

  size_t stack_size = 0;
  bool valid = true;

  for (const char *c = input; *c; c++) {
    if (*c == '(' || *c == '[' || *c == '{') {
      stack[stack_size++] = *c;
      continue;
    }

    if (*c == ')' || *c == ']' || *c == '}') {
      if (stack_size == 0) {
        valid = false;
        goto cleanup;
      }

      char last = stack[--stack_size];

      if ((*c == ')' && last != '(') || (*c == ']' && last != '[') ||
          (*c == '}' && last != '{')) {
        valid = false;
        goto cleanup;
      }
    }
  }

cleanup:
  free(stack);
  return valid && stack_size == 0;
}
