#include "phone_number.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define NUMBER_LEN 10
#define INVALID_NUMBER "0000000000"

char *phone_number_clean(const char *input) {
  if (!input) {
    return NULL;
  }

  char *output = malloc(NUMBER_LEN + 1);

  if (!output) {
    return NULL;
  }

  char digits[NUMBER_LEN + 2] = {0};
  size_t len = 0;

  for (const char *c = input; *c && len < sizeof(digits); ++c) {
    if (isdigit((unsigned char)*c)) {
      digits[len++] = *c;
    }
  }

  const char *number = digits;

  if (len == NUMBER_LEN + 1 && digits[0] == '1') {
    number++;
    len--;
  }

  if (len == NUMBER_LEN && number[0] >= '2' && number[3] >= '2') {
    memcpy(output, number, NUMBER_LEN);
    output[NUMBER_LEN] = '\0';
  } else {
    strcpy(output, INVALID_NUMBER);
  }

  return output;
}
