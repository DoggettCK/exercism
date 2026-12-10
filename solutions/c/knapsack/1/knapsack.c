#include "knapsack.h"

#include <stdlib.h>

static unsigned int max(unsigned int a, unsigned int b) {
  return a >= b ? a : b;
}

unsigned int maximum_value(unsigned int maximum_weight, item_t items[],
                           size_t item_count) {
  size_t cols = maximum_weight + 1;
  size_t len = cols * (item_count + 1);
  unsigned int *table = calloc(len, sizeof(*table));

  if (!table) {
    return 0;
  }

  for (size_t i = 0; i < item_count; i++) {
    item_t item = items[i];
    for (size_t w = 0; w <= maximum_weight; w++) {
      unsigned int skip = table[i * cols + w];
      table[(i + 1) * cols + w] = skip;
      if (item.weight <= w) {
        table[(i + 1) * cols + w] =
            max(skip, table[(i)*cols + w - item.weight] + item.value);
      }
    }
  }

  unsigned int maximum = table[len - 1];
  free(table);
  return maximum;
}
