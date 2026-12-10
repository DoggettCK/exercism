#include "etl.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static int compare_keys(const void *a, const void *b) {
  const new_map *lhs = a;
  const new_map *rhs = b;
  return (lhs->key - rhs->key);
}

int convert(const legacy_map *input, const size_t input_len, new_map **output) {
  if (!output) {
    return 0;
  }

  *output = NULL;

  if (!input || input_len == 0) {
    return 0;
  }

  size_t total_keys = 0;
  for (size_t i = 0; i < input_len; i++) {
    total_keys += strlen(input[i].keys);
  }

  new_map *map = malloc(total_keys * sizeof(*map));

  if (!map) {
    return 0;
  }

  size_t n = 0;

  for (size_t i = 0; i < input_len; i++) {
    for (const char *c = input[i].keys; *c; c++) {
      map[n].key = tolower((unsigned char)*c);
      map[n].value = input[i].value;
      n++;
    }
  }

  qsort(map, total_keys, sizeof(*map), compare_keys);

  *output = map;

  return (int)total_keys;
}
