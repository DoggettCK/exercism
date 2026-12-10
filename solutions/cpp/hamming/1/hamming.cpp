#include "hamming.h"

namespace hamming {

int compute(const std::string &left_strand, const std::string &right_strand) {
  if (left_strand.length() != right_strand.length()) {
    throw std::domain_error("Strands must be of equal length");
  }

  int distance = 0;
  for (size_t i = 0; i < left_strand.length(); ++i) {
    if (left_strand[i] != right_strand[i]) {
      ++distance;
    }
  }

  return distance;
}

} // namespace hamming
