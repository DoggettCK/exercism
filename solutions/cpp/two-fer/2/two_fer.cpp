#include "two_fer.h"

namespace two_fer {

[[nodiscard]] std::string two_fer(std::string_view name) {
  std::string result{"One for "};
  result += name;
  result += ", one for me.";

  return result;
}

} // namespace two_fer
