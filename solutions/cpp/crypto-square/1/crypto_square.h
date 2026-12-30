#pragma once

#include <string>

namespace crypto_square {

class cipher {
public:
  cipher(std::string const &text) : text_{text} {}
  std::string normalized_cipher_text() const;

private:
  std::string text_;
};

} // namespace crypto_square
