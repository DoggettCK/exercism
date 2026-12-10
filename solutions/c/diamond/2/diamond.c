#include "diamond.h"
#include <stdlib.h>
#include <string.h>

char **make_diamond(const char letter) {
  int n = letter - 'A';
  int size = 2 * n + 1;

  char **diamond = malloc((size + 1) * sizeof(*diamond));

  if (!diamond) {
    return NULL;
  }

  for (int i = 0; i < size; i++) {
    char *row = malloc(size + 1);
    if (!row) {
      diamond[i] = NULL;

      free_diamond(diamond);

      return NULL;
    }

    memset(row, ' ', size);
    row[size] = '\0';

    int offset = n - abs(n - i);

    row[n - offset] = row[n + offset] = 'A' + offset;

    diamond[i] = row;
  }

  diamond[size] = NULL;

  return diamond;
}

void free_diamond(char **diamond) {
  if (!diamond) {
    return;
  }

  for (char **row = diamond; *row; row++) {
    free(*row);
  }

  free(diamond);
}
