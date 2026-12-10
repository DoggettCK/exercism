#include "allergies.h"

allergen_list_t get_allergens(int score) {
  allergen_list_t list = {0};

  for (allergen_t a = ALLERGEN_EGGS; a < ALLERGEN_COUNT; a++) {
    list.allergens[a] = is_allergic_to(a, score);
    list.count += list.allergens[a];
  }

  return list;
}

bool is_allergic_to(allergen_t allergen, int score) {
  return score & (1u << allergen);
}
