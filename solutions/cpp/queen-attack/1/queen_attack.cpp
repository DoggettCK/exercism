#include "queen_attack.h"

#include <cmath>
#include <stdexcept>

namespace queen_attack {
namespace {
constexpr int board_size = 8;
}

chess_board::chess_board(std::pair<int, int> white, std::pair<int, int> black)
    : white_queen(white), black_queen(black) {
  if (white_queen.first < 0 || white_queen.first > board_size - 1 ||
      white_queen.second < 0 || white_queen.second > board_size - 1) {
    throw std::domain_error("White queen position is out of bounds");
  }
  if (black_queen.first < 0 || black_queen.first > board_size - 1 ||
      black_queen.second < 0 || black_queen.second > board_size - 1) {
    throw std::domain_error("Black queen position is out of bounds");
  }
  if (white_queen == black_queen) {
    throw std::domain_error("Queens cannot occupy the same position");
  }
}

bool chess_board::can_attack() const {
  return white_queen.first == black_queen.first ||
         white_queen.second == black_queen.second ||
         std::abs(white_queen.first - black_queen.first) ==
             std::abs(white_queen.second - black_queen.second);
}

std::pair<int, int> chess_board::white() const { return white_queen; }
std::pair<int, int> chess_board::black() const { return black_queen; }

} // namespace queen_attack
