#include "kindergarten_garden.h"
#include <string.h>

static plant_t plant_from_symbol(char symbol) {
  switch (symbol) {
  case 'G':
    return GRASS;
  case 'R':
    return RADISHES;
  case 'V':
    return VIOLETS;
  case 'C':
  default:
    return CLOVER;
  }
}

plants_t plants(const char *diagram, const char *student) {
  size_t column = 2 * (size_t)(student[0] - 'A');

  const char *row1 = diagram;
  const char *row2 = strchr(diagram, '\n') + 1;

  return (plants_t){.plants = {plant_from_symbol(row1[column]),
                               plant_from_symbol(row1[column + 1]),
                               plant_from_symbol(row2[column]),
                               plant_from_symbol(row2[column + 1])}};
}
