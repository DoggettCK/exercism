#include "pythagorean_triplet.h"

#include <stdbool.h>

static bool find_b(uint32_t n, uint32_t a, uint32_t *b) {
  // I'll never need algebra
  uint32_t numerator = n * (n - 2 * a);
  uint32_t denominator = 2 * (n - a);

  if (numerator % denominator != 0) {
    return false;
  }

  *b = numerator / denominator;
  return a < *b;
}

triplets_t *triplets_with_sum(uint16_t sum) {
  triplets_t *result = calloc(1, sizeof(*result));

  if (!result) {
    return NULL;
  }

  size_t count = 0;

  for (uint32_t a = 1, b; a < sum / 3u; ++a) {
    count += find_b(sum, a, &b);
  }

  if (count > 0) {
    result->triplets = calloc(count, sizeof(*result->triplets));
    if (!result->triplets) {
      free(result);
      return NULL;
    }
  }

  for (uint32_t a = 1, b; a < sum / 3u; ++a) {
    if (find_b(sum, a, &b)) {
      result->triplets[result->count++] = (triplet_t){a, b, sum - a - b};
    }
  }

  return result;
}

void free_triplets(triplets_t *triplets) {
  if (triplets) {
    free(triplets->triplets);
    free(triplets);
  }
}
