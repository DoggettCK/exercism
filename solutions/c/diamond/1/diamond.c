#include "diamond.h"
#include <stdio.h>
#include <stdlib.h>

char **make_diamond(const char letter) {
  int n = letter - 'A';
  int size = 2 * n + 1;

  char **diamond = malloc(size * sizeof(*diamond));

  if (!diamond) {
    return NULL;
  }

  for (int i = 0; i < size; i++) {
    diamond[i] = calloc(size + 1, sizeof(**diamond));

    if (!diamond[i]) {
      free_diamond(diamond);
      return NULL;
    }

    sprintf(diamond[i], "%*s", size, "");
    diamond[i][size] = '\0';

    int offset = i <= n ? i : size - 1 - i;
    diamond[i][n - offset] = 'A' + offset;
    diamond[i][n + offset] = 'A' + offset;
  }

  return diamond;
}

void free_diamond(char **diamond) {
  if (!diamond) {
    return;
  }

  for (int i = 0; diamond[i]; i++) {
    free(diamond[i]);
  }

  free(diamond);
}
