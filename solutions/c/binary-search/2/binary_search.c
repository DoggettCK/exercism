#include "binary_search.h"

const int *binary_search(int value, const int *arr, size_t length) {
  if (!arr) {
    return NULL;
  }

  size_t low = 0;
  size_t high = length;

  while (low < high) {
    size_t mid = low + (high - low) / 2;

    if (arr[mid] < value) {
      low = mid + 1;
    } else if (arr[mid] > value) {
      high = mid;
    } else {
      return &arr[mid];
    }
  }

  return NULL;
}
