#include "flower_field.h"
#include <stdlib.h>
#include <string.h>

static int count_adjacent_flowers(const char **garden, size_t rows, size_t cols,
                                  size_t row, size_t col) {
  int count = 0;

  for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
      // size_t going below zero wraps to SIZE_MAX, failing the bounds check
      size_t r = row + dr;
      size_t c = col + dc;
      if (r < rows && c < cols && garden[r][c] == '*') {
        count++;
      }
    }
  }

  return count;
}
char **annotate(const char **garden, const size_t rows) {
  if (!garden || rows == 0) {
    return NULL;
  }

  char **annotated_garden = calloc(rows + 1, sizeof(char *));

  if (!annotated_garden) {
    return NULL;
  }

  const size_t cols = strlen(garden[0]);

  for (size_t r = 0; r < rows; ++r) {
    annotated_garden[r] = calloc(cols + 1, 1);

    if (!annotated_garden[r]) {
      free_annotation(annotated_garden);
      return NULL;
    }

    for (size_t c = 0; c < cols; ++c) {
      if (garden[r][c] == '*') {
        annotated_garden[r][c] = '*';
      } else {
        int count = count_adjacent_flowers(garden, rows, cols, r, c);
        annotated_garden[r][c] = count ? (char)('0' + count) : ' ';
      }
    }
  }

  return annotated_garden;
}

void free_annotation(char **annotation) {
  if (!annotation) {
    return;
  }

  for (char **row = annotation; *row; ++row) {
    free(*row);
  }
  free(annotation);
}
