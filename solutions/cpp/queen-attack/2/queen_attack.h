#pragma once

#include <utility>

namespace queen_attack {

using position = std::pair<int, int>;

class chess_board {
public:
  chess_board(position white, position black);
  [[nodiscard]] bool can_attack() const;
  [[nodiscard]] position white() const { return white_queen; }
  [[nodiscard]] position black() const { return black_queen; }

private:
  position white_queen;
  position black_queen;
};

} // namespace queen_attack
