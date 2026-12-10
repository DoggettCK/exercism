#include "hamming.h"
#include <stddef.h>
#include <string.h>

int compute(const char *lhs, const char *rhs) {
  if (lhs == NULL || rhs == NULL) {
    return -1;
  }

  size_t length = strlen(lhs);
  if (length != strlen(rhs)) {
    return -1;
  }

  int hamming_distance = 0;

  for (size_t i = 0; i < length; i++) {
    if (lhs[i] != rhs[i]) {
      hamming_distance++;
    }
  }

  return hamming_distance;
}
