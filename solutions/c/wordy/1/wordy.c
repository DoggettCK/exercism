#include "wordy.h"

#include <stdlib.h>
#include <string.h>

bool answer(const char *question, int *result) {
  if (!question) {
    return false;
  }

  int len = strlen(question);

  if (len <= 8) {
    return false;
  }

  if (strncmp(question, "What is ", 8) || question[len - 1] != '?') {
    return false;
  }

  char *expression = (char *)question + 8;
  char *actual_end = (char *)question + len - 1;

  char *end;
  long accum = strtol(expression, &end, 10);

  if (end == expression) {
    return false;
  }

  for (const char *p = end; p < actual_end; p++) {
    if (*p == ' ') {
      continue;
    }
    long arg = strtol(p, &end, 10);
    if (end != p) {
      return false;
    }

    if (!strncmp(p, "plus ", 5)) {
      arg = strtol(p + 5, &end, 10);
      if (end == p + 5) {
        return false;
      }
      accum += arg;
      p = end - 1;
    } else if (!strncmp(p, "minus ", 6)) {
      arg = strtol(p + 6, &end, 10);
      if (end == p + 6) {
        return false;
      }
      accum -= arg;
      p = end - 1;
    } else if (!strncmp(p, "multiplied by ", 13)) {
      arg = strtol(p + 13, &end, 10);
      if (end == p + 13) {
        return false;
      }
      accum *= arg;
      p = end - 1;
    } else if (!strncmp(p, "divided by ", 11)) {
      arg = strtol(p + 11, &end, 10);
      if (end == p + 11) {
        return false;
      }
      if (arg == 0) {
        return false;
      }
      accum /= arg;
      p = end - 1;
    } else {
      return false;
    }
  }

  *result = (int)accum;

  return true;
}
