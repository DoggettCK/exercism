#include "secret_handshake.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <string_view>

namespace secret_handshake {
namespace {

constexpr std::array<std::string_view, 4> actions{
    "wink",
    "double blink",
    "close your eyes",
    "jump",
};

constexpr int reverse_flag = 1 << actions.size();
} // namespace

std::vector<std::string> commands(int input) {
  std::vector<std::string> out;

  for (std::size_t i = 0; i < actions.size(); ++i) {
    if (input & (1 << i)) {
      out.emplace_back(std::string{actions[i]});
    }
  }

  if ((input & reverse_flag) != 0) {
    std::reverse(out.begin(), out.end());
  }

  return out;
}

} // namespace secret_handshake
