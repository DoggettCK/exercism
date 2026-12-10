#include "pascals_triangle.h"
#include <stdlib.h>

void free_triangle(uint8_t **triangle, size_t rows) {
  if (!triangle) {
    return;
  }

  for (size_t i = 0; i < rows; i++) {
    free(triangle[i]);
  }

  free(triangle);
}

uint8_t **create_triangle(size_t rows) {
  // Expects [[0]] for 0 rows
  size_t size = rows ? rows : 1;

  uint8_t **triangle = malloc(size * sizeof(*triangle));

  if (!triangle) {
    return NULL;
  }

  for (size_t i = 0; i < size; i++) {
    triangle[i] = calloc(size, sizeof(**triangle));

    if (!triangle[i]) {

      free_triangle(triangle, i);
      return NULL;
    }
  }

  for (size_t i = 0; i < rows; i++) {
    triangle[i][0] = 1;
    triangle[i][i] = 1;

    for (size_t j = 1; j < i; j++) {
      triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
    }
  }

  return triangle;
}
