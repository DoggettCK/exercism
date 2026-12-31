#include "roman_numerals.h"

namespace roman_numerals {
std::string convert(int number) {
  std::string result;

  const std::pair<int, std::string> roman_numerals[] = {
      {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"}, {100, "C"},
      {90, "XC"},  {50, "L"},   {40, "XL"}, {10, "X"},   {9, "IX"},
      {5, "V"},    {4, "IV"},   {1, "I"}};

  for (const auto &[value, numeral] : roman_numerals) {
    while (number >= value) {
      result += numeral;
      number -= value;
    }
  }

  return result;
}
} // namespace roman_numerals
