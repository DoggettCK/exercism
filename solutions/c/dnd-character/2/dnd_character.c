#include "dnd_character.h"
#include <stdlib.h>

enum {
  DIE_SIDES = 6,
  DICE_ROLLS = 4,
  BASE_HITPOINTS = 10,
};

static int roll(int sides) { return rand() % sides + 1; }

int ability(void) {
  int first = roll(DIE_SIDES);
  int total = first;
  int lowest = first;

  for (int i = 1; i < DICE_ROLLS; i++) {
    int value = roll(DIE_SIDES);

    total += value;

    if (value < lowest) {
      lowest = value;
    }
  }

  return total - lowest;
}

int modifier(int score) { return score / 2 - 5; }

dnd_character_t make_dnd_character(void) {
  dnd_character_t character = {
      .strength = ability(),
      .dexterity = ability(),
      .constitution = ability(),
      .intelligence = ability(),
      .wisdom = ability(),
      .charisma = ability(),
  };

  character.hitpoints = BASE_HITPOINTS + modifier(character.constitution);

  return character;
}
