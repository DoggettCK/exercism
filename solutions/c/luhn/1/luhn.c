#include "luhn.h"
#include <stdbool.h>
#include <string.h>

bool luhn(const char *num) {
  int sum = 0;
  int len = strlen(num);

  if (len < 2) {
    return false;
  }

  bool double_digit = false;
  int digits_count = 0;

  for (int i = len - 1; i >= 0; i--) {
    if (num[i] == ' ') {
      continue;
    }

    if (num[i] < '0' || num[i] > '9') {
      return false;
    }

    int digit = num[i] - '0';

    if (double_digit) {
      int doubled = digit * 2;
      if (doubled > 9) {
        sum += doubled - 9;
      } else {
        sum += doubled;
      }
    } else {
      sum += digit;
    }

    double_digit = !double_digit;
    digits_count++;
  }

  return digits_count > 1 && sum % 10 == 0;
}
