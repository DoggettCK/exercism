#include "resistor_color_trio.h"
#include <stdint.h>

resistor_value_t color_code(const resistor_band_t bands[3]) {
  resistor_value_t result;
  uint64_t value = bands[0] * 10 + bands[1];
  for (unsigned int i = 0; i < bands[2]; i++) {
    value *= 10;
  }

  if (value >= 1000000000) {
    result.unit = GIGAOHMS;
    result.value = value / 1000000000;
  } else if (value >= 1000000) {
    result.unit = MEGAOHMS;
    result.value = value / 1000000;
  } else if (value >= 1000) {
    result.unit = KILOOHMS;
    result.value = value / 1000;
  } else {
    result.unit = OHMS;
    result.value = value;
  }

  return result;
}
