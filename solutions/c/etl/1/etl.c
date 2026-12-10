#include "etl.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

//
// legacy_map input[] = {{1, "A"}};
// new_map expected_map[] = {{'a', 1}};
//
int convert(const legacy_map *input, const size_t input_len, new_map **output) {
  if (!input || input_len == 0 || !output) {
    return 0;
  }

  size_t total_keys = 0;
  for (size_t i = 0; i < input_len; i++) {
    total_keys += strlen(input[i].keys);
  }

  *output = malloc(total_keys * sizeof(new_map));
  if (!output) {
    return 0;
  }

  for (size_t i = 0, j = 0; i < input_len; i++) {
    for (size_t k = 0; k < strlen(input[i].keys); k++, j++) {
      (*output)[j].key = tolower(input[i].keys[k]);
      (*output)[j].value = input[i].value;
    }
  }

  // sort the output array by key in ascending order
  for (size_t i = 0; i < total_keys - 1; i++) {
    for (size_t j = i + 1; j < total_keys; j++) {
      if ((*output)[i].key > (*output)[j].key) {
        new_map temp = (*output)[i];
        (*output)[i] = (*output)[j];
        (*output)[j] = temp;
      }
    }
  }

  return total_keys;
}
