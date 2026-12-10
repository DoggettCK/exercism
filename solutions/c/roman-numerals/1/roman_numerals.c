#include "roman_numerals.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static const struct {
  unsigned int value;
  const char *numeral;
} roman_numerals[] = {{1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
                      {100, "C"},  {90, "XC"},  {50, "L"},  {40, "XL"},
                      {10, "X"},   {9, "IX"},   {5, "V"},   {4, "IV"},
                      {1, "I"}};

#define ROMAN_NUMERALS_COUNT                                                   \
  (sizeof(roman_numerals) / sizeof(roman_numerals[0]))
#define MAX_STRING_SIZE 64

char *to_roman_numeral(unsigned int number) {
  if (number == 0) {
    return NULL;
  }

  char *result = calloc(MAX_STRING_SIZE, sizeof(*result));

  if (!result) {
    return NULL;
  }

  for (size_t i = 0; i < ROMAN_NUMERALS_COUNT; i++) {
    while (number >= roman_numerals[i].value) {
      strcat(result, roman_numerals[i].numeral);
      number -= roman_numerals[i].value;
    }
  }

  return result;
}
