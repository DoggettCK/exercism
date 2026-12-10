#include "all_your_base.h"

size_t rebase(int8_t input_digits[DIGITS_ARRAY_SIZE], int16_t input_base,
              int16_t output_base, size_t input_length) {
  if (input_base <= 1 || output_base <= 1 || input_length == 0) {
    return 0;
  }

  int32_t input_value = 0;
  int32_t output_value = 0;

  int32_t base_acc = 1;

  for (size_t i = input_length; i > 0; --i) {
    int8_t digit = input_digits[i - 1];
    if (digit < 0 || digit >= input_base) {
      return 0;
    }
    input_value += digit * base_acc;
    base_acc *= input_base;
  }

  if (input_value == 0) {
    input_digits[0] = 0;
    return 1;
  }

  size_t output_length = 0;
  while (input_value > 0) {
    output_value = input_value % output_base;
    input_digits[output_length++] = output_value;
    input_value /= output_base;
  }

  for (size_t i = 0; i < output_length / 2; ++i) {
    int8_t temp = input_digits[i];
    input_digits[i] = input_digits[output_length - 1 - i];
    input_digits[output_length - 1 - i] = temp;
  }

  return output_length;
}
