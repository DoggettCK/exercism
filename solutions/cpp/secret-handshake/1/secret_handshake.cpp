#include "secret_handshake.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace secret_handshake {
namespace {
constexpr int reverse_flag = 0b10000;

constexpr std::array<std::string_view, 4> actions{
    "wink",
    "double blink",
    "close your eyes",
    "jump",
};

} // namespace

std::vector<std::string> commands(int input) {
  std::vector<std::string> out;

  for (std::size_t i = 0; i < actions.size(); ++i) {
    if (input & (1 << i)) {
      out.push_back(std::string{actions[i]});
    }
  }

  if (int(input & reverse_flag)) {
    std::reverse(out.begin(), out.end());
  }

  return out;
}

} // namespace secret_handshake
