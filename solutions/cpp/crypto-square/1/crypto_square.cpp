#include "crypto_square.h"

#include <cctype>

namespace crypto_square {

std::string cipher::normalized_cipher_text() const {
  std::size_t len = 0;

  for (unsigned char c : text_) {
    if (std::isalnum(c)) {
      ++len;
    }
  }

  if (len == 0) {
    return "";
  }

  std::size_t cols = 1;

  while (cols * cols < len) {
    ++cols;
  }

  std::size_t rows = (len + cols - 1) / cols; // ceil(len/cols)
  std::size_t out_len = cols * (rows + 1) - 1;

  std::string out(out_len, ' ');

  std::size_t i = 0;
  for (unsigned char c : text_) {
    if (!std::isalnum(c)) {
      continue;
    }

    std::size_t row = i / cols;
    std::size_t col = i % cols;

    out[col * (rows + 1) + row] = std::tolower(c);
    ++i;
  }

  return out;
}

} // namespace crypto_square
