#include "armstrong_numbers.h"

#include <cmath>

namespace armstrong_numbers {

bool is_armstrong_number(int candidate) {
  int digits = log10(candidate) + 1;
  int sum = 0;
  int temp = candidate;

  while (temp > 0) {
    int digit = temp % 10;
    sum += pow(digit, digits);
    temp /= 10;
  }

  return sum == candidate;
}

} // namespace armstrong_numbers
