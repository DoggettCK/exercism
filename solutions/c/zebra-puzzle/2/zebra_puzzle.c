#include "zebra_puzzle.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum { N_HOUSES = 5, N_PERMS = 120 };
enum color { RED, GREEN, IVORY, YELLOW, BLUE };
enum nationality { NORWEGIAN, ENGLISHMAN, SPANIARD, UKRAINIAN, JAPANESE };
enum pet { DOG, SNAILS, FOX, HORSE, ZEBRA };
enum drink { COFFEE, TEA, MILK, ORANGE_JUICE, WATER };
enum hobbies { DANCING, PAINTING, READING, FOOTBALL, CHESS };
enum house { FIRST, SECOND, THIRD, FOURTH, FIFTH };

static const char *nationality_names[N_HOUSES] = {
    "Norwegian", "Englishman", "Spaniard", "Ukrainian", "Japanese",
};

// Each row maps an attribute value (e.g. RED) to the house it occupies
static int permutations[N_PERMS][N_HOUSES];

static bool same_house(int a, int b) { return a == b; }
static bool right_of(int a, int b) { return a == b + 1; }
static bool next_to(int a, int b) { return abs(a - b) == 1; }

static void build_permutations(int *current, bool *used, int depth,
                               int *count) {
  if (depth == N_HOUSES) {
    memcpy(permutations[*count], current, sizeof(permutations[0]));
    (*count)++;
    return;
  }

  for (int v = 0; v < N_HOUSES; v++) {
    if (used[v]) {
      continue;
    }
    used[v] = true;
    current[depth] = v;
    build_permutations(current, used, depth + 1, count);
    used[v] = false;
  }
}

static void init_permutations(void) {
  int current[N_HOUSES];
  bool used[N_HOUSES] = {false};
  int count = 0;

  build_permutations(current, used, 0, &count);
}

// Each check runs at the shallowest loop where all its categories are known.
// Numbers refer to the clues in README.md.

static bool colors_ok(const int *color) {
  return right_of(color[GREEN], color[IVORY]); // 6
}

static bool nationalities_ok(const int *color, const int *nationality) {
  return same_house(nationality[NORWEGIAN], FIRST) &&       // 10
         same_house(nationality[ENGLISHMAN], color[RED]) && // 2
         next_to(nationality[NORWEGIAN], color[BLUE]);      // 15
}

static bool pets_ok(const int *nationality, const int *pet) {
  return same_house(pet[DOG], nationality[SPANIARD]); // 3
}

static bool drinks_ok(const int *color, const int *nationality,
                      const int *drink) {
  return same_house(drink[COFFEE], color[GREEN]) &&        // 4
         same_house(drink[TEA], nationality[UKRAINIAN]) && // 5
         same_house(drink[MILK], THIRD);                   // 9
}

static bool hobbies_ok(const int *color, const int *nationality, const int *pet,
                       const int *drink, const int *hobby) {
  return same_house(hobby[DANCING], pet[SNAILS]) &&          // 7
         same_house(hobby[PAINTING], color[YELLOW]) &&       // 8
         next_to(hobby[READING], pet[FOX]) &&                // 11
         next_to(hobby[PAINTING], pet[HORSE]) &&             // 12
         same_house(hobby[FOOTBALL], drink[ORANGE_JUICE]) && // 13
         same_house(hobby[CHESS], nationality[JAPANESE]);    // 14
}

static const char *resident_of(const int *nationality, int house) {
  for (int i = 0; i < N_HOUSES; i++) {
    if (nationality[i] == house) {
      return nationality_names[i];
    }
  }

  return NULL;
}

solution_t solve_puzzle(void) {
  init_permutations();

  for (int c = 0; c < N_PERMS; c++) {
    const int *color = permutations[c];

    if (!colors_ok(color)) {
      continue;
    }

    for (int n = 0; n < N_PERMS; n++) {
      const int *nationality = permutations[n];

      if (!nationalities_ok(color, nationality)) {
        continue;
      }

      for (int p = 0; p < N_PERMS; p++) {
        const int *pet = permutations[p];

        if (!pets_ok(nationality, pet)) {
          continue;
        }

        for (int d = 0; d < N_PERMS; d++) {
          const int *drink = permutations[d];

          if (!drinks_ok(color, nationality, drink)) {
            continue;
          }

          for (int h = 0; h < N_PERMS; h++) {
            const int *hobby = permutations[h];

            if (!hobbies_ok(color, nationality, pet, drink, hobby)) {
              continue;
            }

            return (solution_t){
                .drinks_water = resident_of(nationality, drink[WATER]),
                .owns_zebra = resident_of(nationality, pet[ZEBRA]),
            };
          }
        }
      }
    }
  }

  return (solution_t){NULL, NULL}; // No solution found
}
