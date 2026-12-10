#include "variable_length_quantity.h"

#define CONTINUATION_BIT 0x80
#define DATA_BITS 7
#define DATA_MASK 0x7F
#define MAX_BYTES 5

int encode(const uint32_t *integers, size_t integers_len, uint8_t *output) {
  int written_count = 0;

  for (size_t i = 0; i < integers_len; i++) {
    uint32_t value = integers[i];
    uint8_t buffer[MAX_BYTES];
    size_t index = 0;

    do {
      buffer[index++] = value & DATA_MASK;
      value >>= DATA_BITS;
    } while (value > 0);

    // Set the continuation bit for all but the last byte and write the bytes in
    // reverse order
    for (size_t j = index - 1; j > 0; j--) {
      *output++ = buffer[j] | CONTINUATION_BIT;
      written_count++;
    }

    *output++ = buffer[0];
    written_count++;
  }

  return written_count;
}

int decode(const uint8_t *bytes, size_t buffer_len, uint32_t *output) {
  if (bytes[buffer_len - 1] & CONTINUATION_BIT) {
    return -1;
  }

  int read_count = 0;
  int current = 0;

  for (size_t i = 0; i < buffer_len; i++) {
    current = (current << DATA_BITS) | (bytes[i] & DATA_MASK);
    if ((bytes[i] & CONTINUATION_BIT) == 0) {
      *output++ = current;
      current = 0;
      read_count++;
    }
  }

  return read_count;
}
