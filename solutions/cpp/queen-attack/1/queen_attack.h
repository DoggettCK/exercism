#pragma once

#include <utility>

namespace queen_attack {

class chess_board {
public:
  chess_board(std::pair<int, int> white, std::pair<int, int> black);
  bool can_attack() const;
  std::pair<int, int> white() const;
  std::pair<int, int> black() const;

private:
  std::pair<int, int> white_queen;
  std::pair<int, int> black_queen;
};

} // namespace queen_attack
