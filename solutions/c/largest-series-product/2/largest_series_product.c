#include "largest_series_product.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int64_t largest_series_product(const char *digits, size_t span) {
  size_t len = strlen(digits);

  if (span > len) {
    return -1;
  }

  for (size_t i = 0; i < len; i++) {
    if (!isdigit(digits[i])) {
      return -1;
    }
  }

  int64_t max_product = 0;

  for (size_t i = 0; i + span <= len; i++) {
    int64_t product = 1;

    for (size_t j = 0; j < span; j++) {
      product *= digits[i + j] - '0';
    }

    if (product > max_product) {
      max_product = product;
    }
  }

  return max_product;
}
