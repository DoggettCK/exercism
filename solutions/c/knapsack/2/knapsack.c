#include "knapsack.h"

#include <stdlib.h>

static unsigned int max(unsigned int a, unsigned int b) {
  return a >= b ? a : b;
}

unsigned int maximum_value(unsigned int maximum_weight, item_t items[],
                           size_t item_count) {
  size_t cols = (size_t)maximum_weight + 1;
  unsigned int (*table)[cols] = calloc(item_count + 1, sizeof(*table));

  if (!table) {
    return 0;
  }

  for (size_t i = 1; i <= item_count; i++) {
    const item_t *item = &items[i - 1];
    for (size_t w = 0; w < cols; w++) {
      table[i][w] = table[i - 1][w];
      if (item->weight <= w) {
        table[i][w] =
            max(table[i][w], table[i - 1][w - item->weight] + item->value);
      }
    }
  }

  unsigned int result = table[item_count][maximum_weight];
  free(table);
  return result;
}
