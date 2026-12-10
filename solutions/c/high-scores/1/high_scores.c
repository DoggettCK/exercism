#include "high_scores.h"

#define TOP_SCORES_ARRAY_SIZE (3)

int32_t latest(const int32_t *scores, size_t scores_len) {
  return scores[scores_len - 1];
}

int32_t personal_best(const int32_t *scores, size_t scores_len) {
  int32_t best = scores[0];

  for (size_t i = 1; i < scores_len; i++) {
    if (scores[i] > best) {
      best = scores[i];
    }
  }

  return best;
}

size_t personal_top_three(const int32_t *scores, size_t scores_len,
                          int32_t *output) {
  size_t top_count = 0;

  for (size_t i = 0; i < scores_len; i++) {
    int32_t score = scores[i];

    // Insert the score into the output array in sorted order
    size_t j = top_count;

    while (j > 0 && output[j - 1] < score) {
      output[j] = output[j - 1];
      j--;
    }

    if (j < TOP_SCORES_ARRAY_SIZE) {
      output[j] = score;

      if (top_count < TOP_SCORES_ARRAY_SIZE) {
        top_count++;
      }
    }
  }

  return top_count;
}
