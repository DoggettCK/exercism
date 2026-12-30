#include "series.h"

#include <stdexcept>

namespace series {

std::vector<std::string> slice(const std::string &digits, std::size_t length) {
  if (length == 0 || length > digits.size()) {
    throw std::domain_error("Invalid slice length");
  }

  std::vector<std::string> result;

  for (std::size_t i = 0; i <= digits.size() - length; ++i) {
    result.push_back(digits.substr(i, length));
  }

  return result;
}

} // namespace series
