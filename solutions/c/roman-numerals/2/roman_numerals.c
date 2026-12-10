#include "roman_numerals.h"
#include <stdlib.h>
#include <string.h>

static const struct {
  unsigned int value;
  const char *numeral;
} roman_numerals[] = {{1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
                      {100, "C"},  {90, "XC"},  {50, "L"},  {40, "XL"},
                      {10, "X"},   {9, "IX"},   {5, "V"},   {4, "IV"},
                      {1, "I"}};

#define MAX_ROMAN_VALUE 3999
#define MAX_STRING_SIZE 15 // MMMDCCCLXXXVIII
#define ROMAN_NUMERALS_COUNT                                                   \
  (sizeof(roman_numerals) / sizeof(roman_numerals[0]))

char *to_roman_numeral(unsigned int number) {
  if (number == 0 || number > MAX_ROMAN_VALUE) {
    return NULL;
  }

  char *result = calloc(MAX_STRING_SIZE, sizeof(*result));

  if (!result) {
    return NULL;
  }

  char *cursor = result;

  for (size_t i = 0; i < ROMAN_NUMERALS_COUNT; i++) {
    size_t len = strlen(roman_numerals[i].numeral);

    while (number >= roman_numerals[i].value) {
      memcpy(cursor, roman_numerals[i].numeral, len);
      cursor += len;
      number -= roman_numerals[i].value;
    }
  }

  *cursor = '\0'; // zeroed by callow, but just to be explicit

  return result;
}
