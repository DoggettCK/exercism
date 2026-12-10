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
  if (rows == 0) {
    uint8_t **triangle = calloc(1, sizeof(uint8_t *));
    if (!triangle) {
      return NULL;
    }
    uint8_t *row = calloc(1, sizeof(uint8_t));
    if (!row) {
      free(triangle);
      return NULL;
    }
    triangle[0] = row;
    return triangle;
  }

  uint8_t **triangle = malloc(rows * sizeof(uint8_t *));

  if (!triangle) {
    return NULL;
  }

  for (size_t i = 0; i < rows; i++) {
    triangle[i] = calloc(rows, sizeof(uint8_t));

    if (!triangle[i]) {

      free_triangle(triangle, i);
      return NULL;
    }
    triangle[i][0] = 1;
    triangle[i][i] = 1;

    for (size_t j = 1; j < i; j++) {
      triangle[i][j] = triangle[i - 1][j - 1] + triangle[i - 1][j];
    }
  }

  return triangle;
}
