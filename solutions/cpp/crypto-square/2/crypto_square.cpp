#include "crypto_square.h"

#include <cctype>
#include <cstddef>

namespace crypto_square {
namespace {
std::string normalize(std::string_view text) {
  std::string out;
  out.reserve(text.size());

  for (unsigned char c : text) {
    if (std::isalnum(c)) {
      out += static_cast<char>(std::tolower(c));
    }
  }

  return out;
}
} // namespace

cipher::cipher(std::string_view text) : normalized_{normalize(text)} {}

std::string cipher::normalized_cipher_text() const {
  const std::size_t len = normalized_.size();

  std::size_t cols = 1;

  while (cols * cols < len) {
    ++cols;
  }

  const std::size_t rows = (len + cols - 1) / cols;

  const std::size_t chunk_width = rows + 1;
  std::string out(cols * chunk_width - 1, ' ');

  for (std::size_t i = 0; i < len; ++i) {
    out[(i % cols) * chunk_width + i / cols] = normalized_[i];
  }

  return out;
}

} // namespace crypto_square
