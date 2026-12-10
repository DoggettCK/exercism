#include "spiral_matrix.h"
#include <stdlib.h>

spiral_matrix_t *spiral_matrix_create(int size) {
  spiral_matrix_t *matrix =
      (spiral_matrix_t *)calloc(1, sizeof(spiral_matrix_t));
  matrix->size = size;

  if (size <= 0) {
    matrix->matrix = NULL;
    return matrix;
  }

  matrix->matrix = calloc(size, sizeof(int *));
  for (int i = 0; i < size; i++) {
    matrix->matrix[i] = calloc(size, sizeof(int));
  }

  int r = 0, c = 0;
  int dr = 0, dc = 1;

  for (int value = 1; value <= size * size; value++) {
    matrix->matrix[r][c] = value;
    int nr = r + dr;
    int nc = c + dc;

    if (nr < 0 || nr >= size || nc < 0 || nc >= size ||
        matrix->matrix[nr][nc] != 0) {
      int temp = dr;
      dr = dc;
      dc = -temp;
    }

    r += dr;
    c += dc;
  }
  return matrix;
}

void spiral_matrix_destroy(spiral_matrix_t *matrix) {
  if (!matrix) {
    return;
  }

  if (matrix->size <= 0 || !matrix->matrix) {
    free(matrix);
    return;
  }

  for (int i = 0; i < matrix->size; i++) {
    free(matrix->matrix[i]);
  }
  free(matrix->matrix);
  free(matrix);
}
