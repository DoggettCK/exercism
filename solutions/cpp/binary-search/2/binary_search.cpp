#include "binary_search.h"

#include <stdexcept>

namespace binary_search {

std::size_t find(const std::vector<int> &haystack, int needle) {
  std::size_t left = 0;
  std::size_t right = haystack.size();

  while (left < right) {
    std::size_t mid = left + (right - left) / 2;

    if (haystack[mid] == needle) {
      return mid;
    } else if (haystack[mid] < needle) {
      left = mid + 1;
    } else {
      right = mid;
    }
  }

  throw std::domain_error("Needle not found in haystack");
}

} // namespace binary_search
