#include "pythagorean_triplet.h"

triplets_t *triplets_with_sum(uint16_t sum) {
  triplets_t *result = calloc(1, sizeof(*result));

  if (!result) {
    return NULL;
  }

  triplet_t *triplets = calloc(sum, sizeof(*triplets));

  if (!triplets) {
    free(result);
    return NULL;
  }

  size_t count = 0;

  for (uint16_t a = 1; a < sum / 3; ++a) {
    for (uint16_t b = a + 1; b < sum / 2; ++b) {
      uint16_t c = sum - a - b;
      if (a * a + b * b == c * c) {
        triplets[count++] = (triplet_t){a, b, c};
      }
    }
  }

  result->count = count;
  result->triplets = realloc(triplets, count * sizeof(*triplets));

  if (!result->triplets) {
    free(triplets);
    free(result);
    return NULL;
  }

  return result;
}

void free_triplets(triplets_t *triplets) {
  if (triplets) {
    free(triplets->triplets);
    free(triplets);
  }
}
