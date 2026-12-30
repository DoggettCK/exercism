#pragma once

#include <string>
#include <string_view>

namespace crypto_square {

class cipher {
public:
  explicit cipher(std::string_view text);
  std::string normalized_cipher_text() const;

private:
  std::string normalized_;
};

} // namespace crypto_square
