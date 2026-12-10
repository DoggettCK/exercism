#include "spiral_matrix.h"
#include "test-framework/unity_internals.h"
#include <stdlib.h>

spiral_matrix_t *spiral_matrix_create(int size) {
  spiral_matrix_t *spiral = malloc(sizeof(*spiral));
  if (!spiral) {
    return NULL;
  }

  spiral->size = size > 0 ? size : 0;
  spiral->matrix = NULL;

  if (spiral->size == 0) {
    return spiral;
  }

  int **m = calloc(size, sizeof(*m));
  if (!m) {
    spiral_matrix_destroy(spiral);
    return NULL;
  }
  spiral->matrix = m;

  for (int i = 0; i < size; i++) {
    m[i] = calloc(size, sizeof(*m[i]));
    if (!m[i]) {
      spiral_matrix_destroy(spiral);
      return NULL;
    }
  }

  int r = 0, c = 0;
  int dr = 0, dc = 1;

  for (int value = 1; value <= size * size; value++) {
    m[r][c] = value;

    int nr = r + dr;
    int nc = c + dc;

    if (nr < 0 || nr >= size || nc < 0 || nc >= size || m[nr][nc] != 0) {
      int old_dr = dr;
      dr = dc;
      dc = -old_dr;
    }

    r += dr;
    c += dc;
  }

  return spiral;
}

void spiral_matrix_destroy(spiral_matrix_t *spiral) {
  if (!spiral) {
    return;
  }

  if (spiral->matrix) {
    for (int i = 0; i < spiral->size; i++) {
      free(spiral->matrix[i]);
    }
  }

  free(spiral->matrix);
  free(spiral);
}
