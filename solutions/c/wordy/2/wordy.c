#include "wordy.h"

#include <stdlib.h>
#include <string.h>

#define PREFIX "What is "
#define PREFIX_LEN (sizeof(PREFIX) - 1)

static const struct {
  const char *word;
  char op;
} operations[] = {
    {"plus", '+'},
    {"minus", '-'},
    {"multiplied by", '*'},
    {"divided by", '/'},
};

#define OPERATION_COUNT (sizeof(operations) / sizeof(operations[0]))

static bool parse_number(const char **p, long *out) {
  char *end;

  *out = strtol(*p, &end, 10);

  if (end == *p) {
    return false;
  }

  *p = end;

  return true;
}

static bool parse_operation(const char **p, char *op) {
  for (size_t i = 0; i < OPERATION_COUNT; ++i) {
    size_t len = strlen(operations[i].word);

    if (strncmp(*p, operations[i].word, len) == 0) {
      *op = operations[i].op;
      *p += len;
      return true;
    }
  }

  return false;
}

bool answer(const char *question, int *result) {
  if (!question || strncmp(question, PREFIX, PREFIX_LEN) != 0) {
    return false;
  }

  const char *p = question + PREFIX_LEN;
  const char *q_mark = strchr(p, '?');

  if (!q_mark || q_mark[1] != '\0') {
    return false;
  }

  long accum;
  if (!parse_number(&p, &accum)) {
    return false;
  }

  for (;;) {
    p += strspn(p, " ");
    if (p == q_mark) {
      break;
    }

    char op;
    long arg;

    if (!parse_operation(&p, &op) || !parse_number(&p, &arg)) {
      return false;
    }

    switch (op) {
    case '+':
      accum += arg;
      break;
    case '-':
      accum -= arg;
      break;
    case '*':
      accum *= arg;
      break;
    case '/':
      if (arg == 0) {
        return false;
      }
      accum /= arg;
      break;
    default:
      return false;
    }
  }

  *result = (int)accum;

  return true;
}
