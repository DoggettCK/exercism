#include "variable_length_quantity.h"

#define CONTINUATION_BIT 0x80
#define DATA_BITS 7
#define DATA_MASK 0x7F
#define MAX_BYTES 5

int encode(const uint32_t *integers, size_t integers_len, uint8_t *output) {
  size_t written = 0;

  for (size_t i = 0; i < integers_len; i++) {
    uint32_t value = integers[i];
    uint8_t buffer[MAX_BYTES];
    size_t len = 0;
    uint8_t continuation = 0;

    do {
      buffer[len++] = (value & DATA_MASK) | continuation;
      ;
      continuation = CONTINUATION_BIT;
      value >>= DATA_BITS;
    } while (value);

    while (len > 0) {
      output[written++] = buffer[--len];
    }
  }

  return (int)written;
}

int decode(const uint8_t *bytes, size_t buffer_len, uint32_t *output) {
  if (buffer_len == 0 || (bytes[buffer_len - 1] & CONTINUATION_BIT)) {
    return -1;
  }

  int read = 0;
  uint32_t current = 0;

  for (size_t i = 0; i < buffer_len; i++) {
    current = (current << DATA_BITS) | (bytes[i] & DATA_MASK);
    if (!(bytes[i] & CONTINUATION_BIT)) {
      output[read++] = current;
      current = 0;
    }
  }

  return (int)read;
}
