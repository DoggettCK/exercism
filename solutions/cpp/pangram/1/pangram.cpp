#include "pangram.h"

#include <algorithm>
#include <array>
#include <string>

namespace pangram {

bool is_pangram(const std::string &sentence) {
  std::array<bool, 26> seen{false};

  for (char c : sentence) {
    if (std::isalpha(c)) {
      seen[std::tolower(c) - 'a'] = true;
    }
  }
  return std::all_of(seen.begin(), seen.end(), [](bool b) { return b; });
}

} // namespace pangram
