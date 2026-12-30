#include "series.h"

#include <cstddef>
#include <stdexcept>

namespace series {

std::vector<std::string> slice(const std::string_view &digits, int length) {
  const std::size_t width = static_cast<std::size_t>(length);

  if (length <= 0 || width > digits.size()) {
    throw std::domain_error("Invalid slice length");
  }

  const std::size_t count = digits.size() - width + 1;

  std::vector<std::string> result;
  result.reserve(count);

  for (std::size_t i = 0; i < count; ++i) {
    result.emplace_back(digits.substr(i, length));
  }

  return result;
}

} // namespace series
