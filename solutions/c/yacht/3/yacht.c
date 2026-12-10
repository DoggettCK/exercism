#include "yacht.h"
#include <stdbool.h>

#define NUM_DICE 5
#define NUM_FACES 6

int score(dice_t dice, category_t category) {
  int counts[NUM_FACES + 1] = {0}; // indexed by face value, 0 unused
  int total = 0;
  bool all_distinct = true;

  for (int i = 0; i < NUM_DICE; i++) {
    int face = dice.faces[i];
    total += face;
    counts[face]++;
    if (counts[face] > 1) {
      all_distinct = false;
    }
  }

  switch (category) {
  case ONES:
  case TWOS:
  case THREES:
  case FOURS:
  case FIVES:
  case SIXES: {
    int face = category - ONES + 1;
    return counts[face] * face;
  }
  case FULL_HOUSE: {
    bool hasThree = false, hasTwo = false;
    for (int face = 1; face <= NUM_FACES; face++) {
      if (counts[face] == 3) {
        hasThree = true;
      }
      if (counts[face] == 2) {
        hasTwo = true;
      }
    }
    return (hasThree && hasTwo) ? total : 0;
  }
  case FOUR_OF_A_KIND: {
    for (int face = 1; face <= NUM_FACES; face++) {
      if (counts[face] >= 4) {
        return face * 4;
      }
    }
    return 0;
  }
  case LITTLE_STRAIGHT:
    return (all_distinct && counts[6] == 0) ? 30 : 0;
  case BIG_STRAIGHT:
    return (all_distinct && counts[1] == 0) ? 30 : 0;
  case CHOICE: {
    return total;
  }
  case YACHT:
    return (counts[dice.faces[0]] == NUM_DICE) ? 50 : 0;
  }

  return 0;
}
