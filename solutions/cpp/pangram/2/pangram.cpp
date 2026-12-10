#include "pangram.h"

#include <bitset>
#include <cctype>

namespace pangram {

bool is_pangram(const std::string &sentence) {
  std::bitset<26> seen;

  for (unsigned char c : sentence) {
    if (std::isalpha(c)) {
      seen.set(std::tolower(c) - 'a');
    }
  }
  return seen.all();
}

} // namespace pangram
