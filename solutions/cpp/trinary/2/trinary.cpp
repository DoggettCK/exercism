#include "trinary.h"

namespace trinary {

int to_decimal(std::string_view trinary) {
  int decimal = 0;

  for (char digit : trinary) {
    if (digit < '0' || digit > '2') {
      return 0; // Invalid trinary digit
    }

    decimal = decimal * 3 + (digit - '0');
  }

  return decimal;
}

} // namespace trinary
