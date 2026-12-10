#include "all_your_base.h"

static void reverse(int8_t digits[], size_t length) {
  for (size_t i = 0; i < length / 2; ++i) {
    size_t j = length - 1 - i;
    digits[i] ^= digits[j];
    digits[j] ^= digits[i];
    digits[i] ^= digits[j];
  }
}

size_t rebase(int8_t digits[DIGITS_ARRAY_SIZE], int16_t input_base,
              int16_t output_base, size_t input_length) {
  if (input_base < 2 || output_base < 2 || input_length == 0) {
    return 0;
  }

  uint64_t value = 0;

  for (size_t i = 0; i < input_length; ++i) {
    if (digits[i] < 0 || digits[i] >= input_base) {
      return 0;
    }
    value = value * input_base + digits[i];
  }

  size_t length = 0;
  do {
    digits[length++] = (int8_t)(value % output_base);
    value /= output_base;
  } while (value > 0);

  reverse(digits, length);

  return length;
}
