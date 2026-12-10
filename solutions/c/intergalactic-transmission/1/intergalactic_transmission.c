#include "intergalactic_transmission.h"
#include <stddef.h>
#include <stdint.h>

static uint8_t BIT_COUNT_LOOKUP[16] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
};

static uint8_t bits_set(uint8_t byte) {
  return BIT_COUNT_LOOKUP[byte & 0x0F] + BIT_COUNT_LOOKUP[byte >> 4];
}

static uint8_t set_parity(uint8_t byte) { return byte | (bits_set(byte) % 2); }
static uint8_t check_parity(uint8_t byte) {
  return (byte & 0x01) == (bits_set(byte & 0xFE) % 2);
}

int transmit_sequence(uint8_t *buffer, const uint8_t *message,
                      int message_length) {
  if (message_length == 0) {
    return 0;
  }

  uint16_t accum = 0, bits_in_accum = 0;
  size_t out_index = 0;
  uint8_t out_byte;

  for (int i = 0; i < message_length; i++) {
    accum <<= 8;
    accum |= message[i];
    bits_in_accum += 8;

    while (bits_in_accum >= 7) {
      bits_in_accum -= 7;
      out_byte = (accum >> bits_in_accum) << 1;
      buffer[out_index++] = set_parity(out_byte);
    }
  }

  if (bits_in_accum > 0) {
    out_byte = (accum << (7 - bits_in_accum)) << 1;
    buffer[out_index++] = set_parity(out_byte);
  }

  return out_index;
}

int decode_message(uint8_t *buffer, const uint8_t *message,
                   int message_length) {
  if (message_length == 0) {
    return 0;
  }

  uint16_t accum = 0, bits_in_accum = 0;
  size_t out_index = 0;

  for (int i = 0; i < message_length; i++) {
    if (!check_parity(message[i])) {
      return WRONG_PARITY;
    }

    accum <<= 7;
    accum |= (message[i] & 0xFE) >> 1;
    bits_in_accum += 7;

    while (bits_in_accum >= 8) {
      bits_in_accum -= 8;
      buffer[out_index++] = (accum >> bits_in_accum) & 0xFF;
      accum &= (1 << bits_in_accum) - 1; // clear the top 8 bits
    }
  }

  return out_index;
}
