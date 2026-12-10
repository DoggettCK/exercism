#include "queen_attack.h"

#include <cmath>
#include <stdexcept>

namespace queen_attack {
namespace {
constexpr int board_size = 8;

bool on_board(position p) {
  auto [row, col] = p;
  return row >= 0 && row < board_size && col >= 0 && col < board_size;
}
} // namespace

chess_board::chess_board(position white, position black)
    : white_queen(white), black_queen(black) {
  if (!on_board(white_queen)) {
    throw std::domain_error("White queen position is out of bounds");
  }
  if (!on_board(black_queen)) {
    throw std::domain_error("Black queen position is out of bounds");
  }
  if (white_queen == black_queen) {
    throw std::domain_error("Queens cannot occupy the same position");
  }
}

bool chess_board::can_attack() const {
  auto [w_row, w_col] = white_queen;
  auto [b_row, b_col] = black_queen;

  return w_row == b_row || w_col == b_col ||
         std::abs(w_row - b_row) == std::abs(w_col - b_col);
}

} // namespace queen_attack
