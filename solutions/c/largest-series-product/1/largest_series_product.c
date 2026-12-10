#include "largest_series_product.h"
#include <stdlib.h>
#include <string.h>

int64_t largest_series_product(char *digits, size_t span) {
  if (span == 0) {
    return 1;
  }

  size_t len = strlen(digits);

  if (span > len) {
    return -1;
  }

  int64_t max_product = 0;
  int64_t current_product = 1;
  int8_t *numbers = malloc(len * sizeof(*digits));

  if (!numbers) {
    return -1;
  }

  for (size_t i = 0; i < len; i++) {
    if (digits[i] < '0' || digits[i] > '9') {
      free(numbers);
      return -1;
    }
    numbers[i] = digits[i] - '0';
  }

  for (size_t i = 0; i <= len - span; i++) {
    current_product = 1;
    for (size_t j = 0; j < span; j++) {
      current_product *= numbers[i + j];
    }
    if (current_product > max_product) {
      max_product = current_product;
    }
  }

  free(numbers);
  return max_product;
}
