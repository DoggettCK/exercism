#include "dnd_character.h"
#include <stdlib.h>

int roll(int dsize) { return rand() % dsize + 1; }

int ability(void) {
  int lowest = 21;
  int ability_score = 0;

  for (int i = 0; i < 4; i++) {
    int roll_value = roll(6);

    ability_score += roll_value;

    if (roll_value < lowest) {
      lowest = roll_value;
    }
  }

  return ability_score - lowest;
}

int modifier(int score) {
  int base = score - 10;

  if (base < 0) {
    return (base - 1) / 2;
  }
  return base / 2;
}

dnd_character_t make_dnd_character(void) {
  dnd_character_t character;

  character.strength = ability();
  character.dexterity = ability();
  character.constitution = ability();
  character.intelligence = ability();
  character.wisdom = ability();
  character.charisma = ability();
  character.hitpoints = 10 + modifier(character.constitution);

  return character;
}
