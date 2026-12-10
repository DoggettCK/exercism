#include "saddle_points.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint8_t max_u8(uint8_t a, uint8_t b) { return a > b ? a : b; }
static uint8_t min_u8(uint8_t a, uint8_t b) { return a < b ? a : b; }

saddle_points_t *saddle_points(int rows, int columns,
                               uint8_t matrix[rows][columns]) {
  saddle_points_t *result = calloc(1, sizeof(*result));

  if (!result || rows <= 0 || columns <= 0) {
    return result;
  }

  uint8_t *row_maxes = calloc(rows, sizeof(*row_maxes));
  uint8_t *column_mins = calloc(columns, sizeof(*column_mins));
  result->points = malloc((size_t)rows * columns * sizeof(*result->points));

  if (!row_maxes || !column_mins || !result->points) {
    free_saddle_points(result);
    result = NULL;
    goto cleanup;
  }

  memset(column_mins, UINT8_MAX, columns * sizeof(*column_mins));

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      row_maxes[i] = max_u8(row_maxes[i], matrix[i][j]);
      column_mins[j] = min_u8(column_mins[j], matrix[i][j]);
    }
  }

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (matrix[i][j] == row_maxes[i] && matrix[i][j] == column_mins[j]) {
        result->points[result->count++] = (saddle_point_t){
            .row = i + 1,
            .column = j + 1,
        };
      }
    }
  }

cleanup:
  free(row_maxes);
  free(column_mins);
  return result;
}

void free_saddle_points(saddle_points_t *saddle_points) {
  if (saddle_points) {
    free(saddle_points->points);
  }

  free(saddle_points);
}
