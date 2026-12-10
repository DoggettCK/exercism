#include "saddle_points.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint16_t max(uint16_t a, uint16_t b) { return a > b ? a : b; }
static uint16_t min(uint16_t a, uint16_t b) { return a < b ? a : b; }

saddle_points_t *saddle_points(int rows, int columns,
                               uint8_t matrix[rows][columns]) {
  saddle_points_t *result = malloc(sizeof(*result));

  if (!result) {
    return NULL;
  }
  result->count = 0;

  uint8_t *row_maxes = calloc(rows, sizeof(*row_maxes));
  uint8_t *column_mins = calloc(columns, sizeof(*column_mins));

  memset(column_mins, UINT8_MAX, columns * sizeof(*column_mins));

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      row_maxes[i] = max(row_maxes[i], matrix[i][j]);
      column_mins[j] = min(column_mins[j], matrix[i][j]);
    }
  }

  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (matrix[i][j] == row_maxes[i] && matrix[i][j] == column_mins[j]) {
        result->count++;
      }
    }
  }

  if (result->count == 0) {
    free(row_maxes);
    free(column_mins);
    return result;
  }

  result->points = malloc(result->count * sizeof(*result->points));

  if (!result->points) {
    free(row_maxes);
    free(column_mins);
    free(result);
    return NULL;
  }

  size_t index = 0;
  for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
      if (matrix[i][j] == row_maxes[i] && matrix[i][j] == column_mins[j]) {
        result->points[index++] = (saddle_point_t){
            .row = i + 1,
            .column = j + 1,
        };
      }
    }
  }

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
