#include "trinary.h"

namespace trinary {

int to_decimal(std::string_view trinary) {
  int decimal = 0;
  int power = 1;

  for (auto it = trinary.rbegin(); it != trinary.rend(); ++it) {
    char digit = *it;

    if (digit < '0' || digit > '2') {
      return 0; // Invalid trinary digit
    }

    decimal += (digit - '0') * power;
    power *= 3;
  }

  return decimal;
}

} // namespace trinary
