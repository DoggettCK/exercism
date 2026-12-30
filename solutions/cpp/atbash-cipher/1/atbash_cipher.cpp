#include "atbash_cipher.h"

namespace atbash_cipher {
namespace {
constexpr int chunk_size = 5;

unsigned char atbash_char(unsigned char c) {
  if (isalpha(c)) {
    return 'z' - (tolower(c) - 'a');
  }

  return c;
}

std::string transcode(const std::string &input, size_t group_size) {
  std::string output;
  size_t written = 0;

  for (unsigned char c : input) {
    if (!isalnum(c)) {
      continue;
    }

    if (group_size && written > 0 && written % group_size == 0) {
      output += ' ';
    }
    output += atbash_char(c);

    ++written;
  }

  return output;
}
} // namespace

std::string encode(const std::string &input) {
  return transcode(input, chunk_size);
}
std::string decode(const std::string &input) { return transcode(input, 0); }
} // namespace atbash_cipher
