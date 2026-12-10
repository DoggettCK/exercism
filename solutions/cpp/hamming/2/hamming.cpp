#include "hamming.h"

#include <functional>
#include <numeric>
#include <stdexcept>

namespace hamming {

int compute(const std::string &left_strand, const std::string &right_strand) {
  if (left_strand.length() != right_strand.length()) {
    throw std::domain_error("Strands must be of equal length");
  }

  return std::inner_product(left_strand.begin(), left_strand.end(),
                            right_strand.begin(), 0, std::plus<int>(),
                            std::not_equal_to<char>());
}

} // namespace hamming
