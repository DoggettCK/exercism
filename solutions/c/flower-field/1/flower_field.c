#include "flower_field.h"
#include <stdlib.h>
#include <string.h>

char **annotate(const char **garden, const size_t rows) {
  if (!garden || rows == 0) {
    return NULL;
  }

  char **annotated_garden = malloc((rows + 1) * sizeof(char *));
  if (!annotated_garden) {
    return NULL;
  }

  size_t m = 0;

  for (size_t n = 0; n < rows; ++n) {
    char *row = (char *)garden[n];
    m = strlen(row);
    annotated_garden[n] = malloc((m + 1) * sizeof(char));

    if (!annotated_garden[n]) {
      free_annotation(annotated_garden);
      return NULL;
    }

    memcpy(annotated_garden[n], row, m + 1);
  }

  for (size_t i = 0; i < rows; ++i) {
    for (size_t j = 0; j < m; ++j) {
      if (annotated_garden[i][j] == '*') {
        for (int di = -1; di <= 1; ++di) {
          for (int dj = -1; dj <= 1; ++dj) {
            size_t ni = i + di;
            size_t nj = j + dj;

            if (ni < rows && nj < m && annotated_garden[ni][nj] != '*') {
              if (annotated_garden[ni][nj] == ' ') {
                annotated_garden[ni][nj] = '1';
              } else {
                annotated_garden[ni][nj]++;
              }
            }
          }
        }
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
