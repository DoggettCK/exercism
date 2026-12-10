#include "resistor_color_trio.h"
#include <stdint.h>

resistor_value_t color_code(const resistor_band_t bands[3]) {
  uint64_t value = bands[0] * 10 + bands[1];

  for (unsigned int i = 0; i < bands[2]; i++)
    value *= 10;

  resistor_unit_t unit = OHMS;

  while (value >= 1000 && unit < GIGAOHMS) {
    value /= 1000;
    unit++;
  }

  return (resistor_value_t){.value = (uint16_t)value, .unit = unit};
}
