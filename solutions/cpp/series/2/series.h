#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace series {

std::vector<std::string> slice(const std::string_view &digits, int length);

} // namespace series
