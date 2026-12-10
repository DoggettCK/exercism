#include "phone_number.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

char *phone_number_clean(const char *input) {
  if (!input) {
    return NULL;
  }

  char *output = calloc(10, sizeof(*output));

  if (!output) {
    return NULL;
  }

  memset(output, '0', 10);

  bool valid = true;
  bool has_country_code = false;

  size_t len = 0;

  for (const char *c = input; *c; ++c) {
    if (!isnumber(*c)) {
      continue;
    }

    if (*c == '1' && !has_country_code && len == 0) {
      if (!has_country_code) {
        has_country_code = true;
        continue;
      }
    }

    if ((len == 0 || len == 3) && (*c == '0' || *c == '1')) {
      valid = false;
      goto cleanup;
    }

    if (len < 10) {
      output[len++] = *c;
    } else {
      valid = false;
      goto cleanup;
    }
  }

cleanup:
  if (!valid || len != 10) {
    memset(output, '0', 10);
  }
  return output;
}
