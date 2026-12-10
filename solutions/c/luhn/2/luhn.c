#include "luhn.h"
#include <ctype.h>
#include <string.h>

bool luhn(const char *num) {
  int sum = 0;
  int digits_count = 0;

  for (size_t i = strlen(num); i-- > 0;) {
    unsigned char c = (unsigned char)num[i];
    if (c == ' ') {
      continue;
    }

    if (!isdigit(c)) {
      return false;
    }

    int digit = c - '0';

    if (digits_count % 2 == 1) {
      digit *= 2;
      if (digit > 9) {
        digit -= 9;
      }
    }

    sum += digit;
    digits_count++;
  }

  return digits_count > 1 && sum % 10 == 0;
}
