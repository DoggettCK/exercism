#include "intergalactic_transmission.h"
#include <stddef.h>
#include <stdint.h>

#define DATA_BITS 7
#define BIT_MASK 0xFE

static uint8_t BIT_COUNT_LOOKUP[16] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
};

static uint8_t bits_set(uint8_t byte) {
  return BIT_COUNT_LOOKUP[byte & 0x0F] + BIT_COUNT_LOOKUP[byte >> 4];
}

static uint8_t with_parity(uint8_t data) {
  // assumes we only care about the lowest 7 bits
  uint8_t byte = data << 1;
  return byte | (bits_set(byte) % 2);
}

static uint8_t check_parity(uint8_t byte) {
  return (byte & 0x01) == (bits_set(byte & BIT_MASK) % 2);
}

int transmit_sequence(uint8_t *buffer, const uint8_t *message,
                      int message_length) {
  uint16_t accum = 0, bits = 0;
  size_t out = 0;

  for (int i = 0; i < message_length; i++) {
    accum = (accum << 8) | message[i];
    bits += 8;

    while (bits >= DATA_BITS) {
      bits -= DATA_BITS;
      buffer[out++] = with_parity(accum >> bits);
    }
  }

  if (bits > 0) {
    buffer[out++] = with_parity(accum << (DATA_BITS - bits));
  }

  return out;
}

int decode_message(uint8_t *buffer, const uint8_t *message,
                   int message_length) {
  uint16_t accum = 0, bits = 0;
  size_t out = 0;

  for (int i = 0; i < message_length; i++) {
    if (!check_parity(message[i])) {
      return WRONG_PARITY;
    }

    accum = (accum << DATA_BITS) | message[i] >> 1;
    bits += DATA_BITS;

    while (bits >= 8) {
      bits -= 8;
      buffer[out++] = (accum >> bits);
    }
  }

  return out;
}
