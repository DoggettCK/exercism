#include "series.h"
#include <stdlib.h>
#include <string.h>

static void free_substrings(char **substrings, size_t count) {
  for (size_t i = 0; i < count; i++) {
    free(substrings[i]);
  }
  free(substrings);
}

slices_t slices(char *input_text, unsigned int substring_length) {
  slices_t result = {0, NULL};
  size_t text_length = strlen(input_text);

  if (substring_length == 0 || substring_length > text_length) {
    return result;
  }

  size_t count = text_length - substring_length + 1;
  char **substrings = malloc(count * sizeof(*substrings));

  if (!substrings) {
    return result;
  }

  for (size_t i = 0; i < count; i++) {
    substrings[i] = malloc(substring_length + 1);

    if (!substrings[i]) {
      free_substrings(substrings, i);
      return result;
    }

    memcpy(substrings[i], input_text + i, substring_length);
    substrings[i][substring_length] = '\0';
  }

  result.substring_count = count;
  result.substring = substrings;
  return result;
}
