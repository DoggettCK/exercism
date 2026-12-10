#include "zebra_puzzle.h"
#include <stdbool.h>
#include <string.h>

enum color { RED, GREEN, IVORY, YELLOW, BLUE };
enum nationality { NORWEGIAN, ENGLISHMAN, SPANIARD, UKRAINIAN, JAPANESE };
enum pet { DOG, SNAILS, FOX, HORSE, ZEBRA };
enum drink { COFFEE, TEA, MILK, ORANGE_JUICE, WATER };
enum hobbies { DANCING, PAINTING, READING, FOOTBALL, CHESS };
enum house { FIRST, SECOND, THIRD, FOURTH, FIFTH };

static bool same_house(int a, int b) { return a == b; }

static bool immediately_right_of(int a, int b) { return a == b + 1; }

static bool immediately_left_of(int a, int b) { return a == b - 1; }

static bool next_to(int a, int b) {
  return immediately_left_of(a, b) || immediately_right_of(a, b);
}

enum { N_HOUSES = 5, N_PERMS = 120 };
static int permutations[N_PERMS][N_HOUSES];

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

static const char *nationality_names[] = {
    "Norwegian", "Englishman", "Spaniard", "Ukrainian", "Japanese",
};

solution_t solve_puzzle(void) {
  int current[N_HOUSES];
  bool used[N_HOUSES] = {false};
  int count = 0;

  build_permutations(current, used, 0, &count);

  for (int c = 0; c < N_PERMS; c++) {
    int *colors = permutations[c];

    // clue 6: The green house is immediately to the right of the ivory house.
    if (!immediately_right_of(colors[GREEN], colors[IVORY])) {
      continue;
    }

    for (int n = 0; n < N_PERMS; n++) {
      int *nationalities = permutations[n];

      // 2. The Englishman lives in the red house.
      if (!same_house(nationalities[ENGLISHMAN], colors[RED])) {
        continue;
      }

      // 10. The Norwegian lives in the first house.
      if (!same_house(nationalities[NORWEGIAN], FIRST)) {
        continue;
      }

      // 15. The Norwegian lives next to the blue house.
      if (!next_to(nationalities[NORWEGIAN], colors[BLUE])) {
        continue;
      }

      for (int p = 0; p < N_PERMS; p++) {
        int *pets = permutations[p];

        // 3. The Spaniard owns the dog.
        if (!same_house(nationalities[SPANIARD], pets[DOG])) {
          continue;
        }

        // drinks permutations
        for (int d = 0; d < N_PERMS; d++) {
          int *drinks = permutations[d];

          // 4. The person in the green house drinks coffee.
          if (!same_house(colors[GREEN], drinks[COFFEE])) {
            continue;
          }

          // 5. The Ukrainian drinks tea.
          if (!same_house(nationalities[UKRAINIAN], drinks[TEA])) {
            continue;
          }

          // 9. The person in the middle house drinks milk.
          if (!same_house(drinks[MILK], THIRD)) {
            continue;
          }

          for (int h = 0; h < N_PERMS; h++) {
            int *hobbies = permutations[h];

            // 7. The snail owner likes to go dancing.
            if (!same_house(pets[SNAILS], hobbies[DANCING])) {
              continue;
            }

            // 8. The person in the yellow house is a painter.
            if (!same_house(colors[YELLOW], hobbies[PAINTING])) {
              continue;
            }

            // 11. The person who enjoys reading lives in the house next to the
            // person with the fox.
            if (!next_to(hobbies[READING], pets[FOX])) {
              continue;
            }

            // 12. The painter's house is next to the house with the horse.
            if (!next_to(hobbies[PAINTING], pets[HORSE])) {
              continue;
            }

            // 13. The person who plays football drinks orange juice.
            if (!same_house(hobbies[FOOTBALL], drinks[ORANGE_JUICE])) {
              continue;
            }

            // 14. The Japanese person plays chess.
            if (!same_house(nationalities[JAPANESE], hobbies[CHESS])) {
              continue;
            }

            return (solution_t){
                nationality_names[drinks[WATER]],
                nationality_names[pets[ZEBRA]],
            };
          }
        }
      }
    }
  }

  return (solution_t){NULL, NULL}; // No solution found
}
