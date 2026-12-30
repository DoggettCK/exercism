#include "atbash_cipher.h"

#include <cctype>
#include <cstddef>
#include <string_view>

namespace atbash_cipher {
namespace {
constexpr std::size_t encode_group_size = 5;
constexpr std::size_t no_grouping = 0;

char atbash_char(unsigned char c) {
  if (std::isalpha(c)) {
    return static_cast<char>('z' - (std::tolower(c) - 'a'));
  }

  return static_cast<char>(c);
}

std::string transcode(const std::string &input, size_t group_size) {
  std::string output;
  std::size_t spaces =
      group_size != no_grouping ? input.size() / group_size : 0;

  output.reserve(input.size() + spaces);

  std::size_t written = 0;

  for (unsigned char c : input) {
    if (!isalnum(c)) {
      continue;
    }

    if (group_size != no_grouping && written > 0 && written % group_size == 0) {
      output += ' ';
    }
    output += atbash_char(c);
    ++written;
  }

  return output;
}
} // namespace

std::string encode(const std::string &input) {
  return transcode(input, encode_group_size);
}
std::string decode(const std::string &input) {
  return transcode(input, no_grouping);
}
} // namespace atbash_cipher
