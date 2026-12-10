#include "queen_attack.h"
#include <stdbool.h>
#include <stdlib.h>

#define BOARD_SIZE 8

static bool on_board(position_t p) {
  return p.row < BOARD_SIZE && p.column < BOARD_SIZE;
}

attack_status_t can_attack(position_t queen_1, position_t queen_2) {
  if (!on_board(queen_1) || !on_board(queen_2)) {
    return INVALID_POSITION;
  }

  if (queen_1.row == queen_2.row && queen_1.column == queen_2.column) {
    return INVALID_POSITION;
  }

  bool same_row = queen_1.row == queen_2.row;
  bool same_column = queen_1.column == queen_2.column;
  bool same_diagonal =
      abs(queen_1.row - queen_2.row) == abs(queen_1.column - queen_2.column);

  return (same_row || same_column || same_diagonal) ? CAN_ATTACK
                                                    : CAN_NOT_ATTACK;
}
