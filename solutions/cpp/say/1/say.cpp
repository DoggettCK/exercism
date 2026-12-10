#include "say.h"
#include <sstream>
#include <vector>

namespace say {
static std::string ONES[] = {
    "zero",    "one",     "two",       "three",    "four",
    "five",    "six",     "seven",     "eight",    "nine",
    "ten",     "eleven",  "twelve",    "thirteen", "fourteen",
    "fifteen", "sixteen", "seventeen", "eighteen", "nineteen",
};
static std::string TENS[] = {
    "",      "",      "twenty",  "thirty", "forty",
    "fifty", "sixty", "seventy", "eighty", "ninety",
};
static std::string SCALES[] = {
    "",         "thousand",    "million",     "billion",
    "trillion", "quadrillion", "quintillion",
};

std::string in_english(std::int64_t number) {
  if (number < 0 || number > 999999999999) {
    throw std::domain_error("Number out of range");
  }

  if (number == 0) {
    return "zero";
  }

  int64_t n = number;
  std::vector<int> chunks;

  for (; n > 0; n /= 1000) {
    chunks.push_back(n % 1000);
  }

  // iterate over chunks in reverse order
  std::ostringstream oss;
  for (int i = chunks.size() - 1; i >= 0; --i) {
    int chunk = chunks[i];
    if (chunk == 0) {
      continue;
    }

    if (oss.tellp() > 0) {
      oss << " ";
    }

    // hundreds
    if (chunk >= 100) {
      oss << ONES[chunk / 100] << " hundred";
      chunk %= 100;
      if (chunk > 0) {
        oss << " ";
      }
    }

    // tens and ones
    if (chunk >= 20) {
      oss << TENS[chunk / 10];
      chunk %= 10;
      if (chunk > 0) {
        oss << "-" << ONES[chunk];
      }
    } else if (chunk > 0) {
      oss << ONES[chunk];
    }

    // scale
    if (!SCALES[i].empty()) {
      oss << " " << SCALES[i];
    }
  }

  return oss.str();
}

} // namespace say
