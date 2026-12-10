#include "kindergarten_garden.h"
#include <ctype.h>
#include <string.h>

const char *plant_symbols = "CGRV";

plants_t plants(const char *diagram, const char *student) {
  size_t student_index = 2 * (student[0] - 'A');

  size_t i = 0;
  size_t plant_count = 0;
  plant_t result[4] = {0, 0, 0, 0};

  for (const char *c = diagram; *c; c++) {
    if (*c == '\n') {
      i = 0;
      continue;
    }
    if (i < student_index || i > student_index + 1) {
      i++;
      continue;
    }
    result[plant_count++] =
        (plant_t)(strchr(plant_symbols, *c) - plant_symbols);
    i++;
  }

  return (plants_t){.plants = {result[0], result[1], result[2], result[3]}};
}
