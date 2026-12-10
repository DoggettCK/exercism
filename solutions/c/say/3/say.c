#include "say.h"

#include <stdlib.h>
#include <string.h>

#define MAX_INPUT INT64_C(999999999999)
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

static const char *const ONES[] = {
    "zero",    "one",     "two",       "three",    "four",
    "five",    "six",     "seven",     "eight",    "nine",
    "ten",     "eleven",  "twelve",    "thirteen", "fourteen",
    "fifteen", "sixteen", "seventeen", "eighteen", "nineteen",
};

static const char *const TENS[] = {
    "",      "",      "twenty",  "thirty", "forty",
    "fifty", "sixty", "seventy", "eighty", "ninety",
};

static const char *const SCALES[] = {
    "",         "thousand",    "million",     "billion",
    "trillion", "quadrillion", "quintillion",
};

typedef struct {
  char *buf; // if null, count, but don't write
  size_t len;
} cursor_t;

static void append(cursor_t *c, const char *s) {
  size_t n = strlen(s);

  if (c->buf) {
    memcpy(c->buf + c->len, s, n + 1);
  }

  c->len += n;
}

static void append_chunk(cursor_t *c, int n) {
  int64_t hundreds = n / 100;
  int64_t remainder = n % 100;

  if (hundreds > 0) {
    append(c, ONES[hundreds]);
    append(c, " hundred");

    if (remainder > 0) {
      append(c, " ");
    }
  }

  if (remainder >= 20) {
    append(c, TENS[remainder / 10]);

    if (remainder % 10 > 0) {
      append(c, "-");
      append(c, ONES[remainder % 10]);
    }
  } else if (remainder > 0) {
    append(c, ONES[remainder]);
  }
}

static void append_number(cursor_t *c, int64_t n) {
  if (n == 0) {
    append(c, ONES[0]);
    return;
  }

  int chunks[ARRAY_LEN(SCALES)];
  size_t count = 0;

  for (; n > 0; n /= 1000) {
    chunks[count++] = (int)(n % 1000);
  }

  for (size_t i = count; i-- > 0;) {
    if (chunks[i] == 0) {
      continue;
    }

    if (c->len > 0) {
      append(c, " ");
    }

    append_chunk(c, chunks[i]);

    if (i > 0) {
      append(c, " ");
      append(c, SCALES[i]);
    }
  }
}

int say(int64_t input, char **ans) {
  if (input < 0 || input > MAX_INPUT) {
    return -1;
  }

  cursor_t c = {NULL, 0};
  append_number(&c, input);

  char *out = malloc(c.len + 1);

  if (!out) {
    return -1;
  }

  c = (cursor_t){out, 0};
  append_number(&c, input);

  *ans = out;
  return 0;
}
