#include "yacht.h"
#include <stdbool.h>
#include <stdint.h>

int score(dice_t dice, category_t category) {
  uint8_t counts[6] = {0};

  int total = 0;
  for (int i = 0; i < 5; i++) {
    total += dice.faces[i];
    counts[dice.faces[i] - 1]++;
  }

  switch (category) {
  case ONES:
    return counts[0] * 1;
  case TWOS:
    return counts[1] * 2;
  case THREES:
    return counts[2] * 3;
  case FOURS:
    return counts[3] * 4;
  case FIVES:
    return counts[4] * 5;
  case SIXES:
    return counts[5] * 6;
  case FULL_HOUSE: {
    bool hasThree = false, hasTwo = false;
    for (int i = 1; i <= 6; i++) {
      if (counts[i] == 3) {
        hasThree = true;
      }
      if (counts[i] == 2) {
        hasTwo = true;
      }
    }
    if (hasThree && hasTwo) {
      return total;
    }
    break;
  }
  case FOUR_OF_A_KIND: {
    for (int i = 0; i < 6; i++) {
      if (counts[i] >= 4)
        return (i + 1) * 4;
    }
    break;
  }
  case LITTLE_STRAIGHT:
    if (counts[0] == 1 && counts[1] == 1 && counts[2] == 1 && counts[3] == 1 &&
        counts[4] == 1 && counts[5] == 0) {
      return 30;
    }
    break;
  case BIG_STRAIGHT:
    if (counts[0] == 0 && counts[1] == 1 && counts[2] == 1 && counts[3] == 1 &&
        counts[4] == 1 && counts[5] == 1) {
      return 30;
    }
    break;
  case CHOICE: {
    return total;
  }
  case YACHT:
    for (int i = 1; i <= 6; i++) {
      if (counts[i] == 5)
        return 50;
    }
    break;
  }

  return 0;
}
