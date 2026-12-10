#include "series.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

static slices_t create_empty_result(void) {
  char *substrings[] = {""};
  slices_t result = {0, &substrings[0]};

  return result;
}

slices_t slices(char *input_text, unsigned int substring_length) {
  if (substring_length == 0 || substring_length > MAX_SERIES_LENGTH ||
      input_text[0] == '\0') {
    return create_empty_result();
  }

  char **substrings =
      malloc(sizeof(*substrings) * (strlen(input_text) - substring_length + 1));

  size_t pos = 0;

  for (char *c = input_text; *c; c++) {
    if (pos + substring_length > strlen(input_text)) {
      break;
    }

    substrings[pos] = malloc(sizeof(char) * (substring_length + 1));

    if (!substrings[pos]) {
      for (size_t i = 0; i < pos; i++) {
        free(substrings[i]);
      }
      free(substrings);

      return create_empty_result();
    }

    strncpy(substrings[pos], c, substring_length);
    substrings[pos][substring_length] = '\0';

    pos++;
  }

  return (slices_t){pos, substrings};
}
