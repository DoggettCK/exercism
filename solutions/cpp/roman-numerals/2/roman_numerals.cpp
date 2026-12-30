#include "roman_numerals.h"

#include <array>
#include <string_view>

namespace roman_numerals {
namespace {

struct Numeral {
  int value;
  std::string_view symbol;
};

constexpr std::array<Numeral, 13> numerals{{
    {1000, "M"},
    {900, "CM"},
    {500, "D"},
    {400, "CD"},
    {100, "C"},
    {90, "XC"},
    {50, "L"},
    {40, "XL"},
    {10, "X"},
    {9, "IX"},
    {5, "V"},
    {4, "IV"},
    {1, "I"},
}};
} // namespace

std::string convert(int number) {
  std::string result;

  for (const auto &[value, numeral] : numerals) {
    while (number >= value) {
      result += numeral;
      number -= value;
    }
  }

  return result;
}
} // namespace roman_numerals
