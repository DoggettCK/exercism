#include "say.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *p;        // always points at the current '\0'
  size_t room;    // bytes available from p, including '\0'
  bool truncated; // stop further writing
} cursor_t;

const char *const ONES[] = {
    "zero",    "one",     "two",       "three",    "four",
    "five",    "six",     "seven",     "eight",    "nine",
    "ten",     "eleven",  "twelve",    "thirteen", "fourteen",
    "fifteen", "sixteen", "seventeen", "eighteen", "nineteen",
};

const char *const TENS[] = {
    "",      "",      "twenty",  "thirty", "forty",
    "fifty", "sixty", "seventy", "eighty", "ninety",
};

const char *const SUFFIXES[] = {
    "",         "thousand",    "million",     "billion",
    "trillion", "quadrillion", "quintillion",
};

static size_t size_under_100(int64_t n) {
  int64_t tens = n / 10;
  int64_t remainder = n % 10;

  switch (tens) {
  case 0:
  case 1:
    return strlen(ONES[n]);
  default: {
    if (remainder == 0) {
      return strlen(TENS[tens]);
    } else {
      return strlen(TENS[tens]) + strlen("-") + strlen(ONES[remainder]);
    }
  }
  }
}

static size_t size_chunk(int64_t n) {
  int64_t hundreds = n / 100;
  int64_t remainder = n % 100;

  if (hundreds == 0) {
    return size_under_100(remainder);
  }

  if (remainder == 0) {
    return strlen(ONES[hundreds]) + strlen(" hundred") + 1;
  }

  return strlen(ONES[hundreds]) + strlen(" hundred ") + size_chunk(remainder);
}

// includes extra space for null terminator
static size_t calculate_memory_size(int64_t n, int64_t *chunks,
                                    size_t *chunk_count) {
  size_t size = 0;
  if (n == 0) {
    return strlen(ONES[0]) + 1;
  }

  int64_t tmp = n;

  while (tmp > 0) {
    chunks[(*chunk_count)++] = tmp % 1000;
    tmp /= 1000;
  }

  for (int i = *chunk_count - 1; i >= 0; i--) {
    if (chunks[i] == 0) {
      continue;
    }

    size += size_chunk(chunks[i]) + 1;

    if (i > 0) {
      size += strlen(SUFFIXES[i]) + 1;
    }
  }

  return size;
}

static void append(cursor_t *c, const char *s) {
  if (c->truncated) {
    return;
  }

  size_t n = strlcpy(c->p, s, c->room);

  if (n >= c->room) {
    c->truncated = true;
    return;
  }

  c->p += n;
  c->room -= n;
}

static void append_chunk(cursor_t *c, int64_t n) {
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

int say(int64_t input, char **ans) {
  if (input < 0 || input > 999999999999) {
    return -1;
  }

  if (input == 0) {
    *ans = strdup(ONES[0]);
    return 0;
  }

  int64_t chunks[7] = {0};
  size_t chunk_count = 0;

  size_t size = calculate_memory_size(input, chunks, &chunk_count);
  char *out = calloc(1, size);

  if (!out) {
    return -1;
  }

  cursor_t c = {.p = out, .room = size, .truncated = false};
  bool first = true;

  for (size_t i = chunk_count; i-- > 0;) {
    if (chunks[i] == 0) {
      continue;
    }

    if (!first) {
      append(&c, " ");
    }

    append_chunk(&c, chunks[i]);

    if (i > 0) {
      append(&c, " ");
      append(&c, SUFFIXES[i]);
    }
    first = false;
  }

  if (c.truncated) {
    free(out);
    return -1;
  }

  *ans = out;
  return 0;
}
