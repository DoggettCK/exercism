#include "say.h"

#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace say {
namespace {
constexpr std::int64_t max_number = 999'999'999'999;

constexpr static std::array<std::string_view, 20> ones{
    "zero",    "one",     "two",       "three",    "four",
    "five",    "six",     "seven",     "eight",    "nine",
    "ten",     "eleven",  "twelve",    "thirteen", "fourteen",
    "fifteen", "sixteen", "seventeen", "eighteen", "nineteen",
};
constexpr static std::array<std::string_view, 10> tens{
    "",      "",      "twenty",  "thirty", "forty",
    "fifty", "sixty", "seventy", "eighty", "ninety",
};

struct Scale {
  std::int64_t value;
  std::string_view name;
};

constexpr std::array<Scale, 3> scales{{
    Scale{1'000'000'000, "billion"},
    Scale{1'000'000, "million"},
    Scale{1'000, "thousand"},
}};

void append(std::string &out, std::string_view word) {
  if (!out.empty()) {
    out += " ";
  }

  out += word;
}

// Spells out a number in the range [1, 999].
std::string say_chunk(int n) {
  std::string out;

  if (n >= 100) {
    append(out, ones[n / 100]);
    append(out, "hundred");
    n %= 100;
  }

  if (n >= 20) {
    std::string part{tens[n / 10]};

    if (n % 10 != 0) {
      part += "-";
      part += ones[n % 10];
    }

    append(out, part);
  } else if (n > 0) {
    append(out, ones[n]);
  }

  return out;
}
} // namespace

std::string in_english(std::int64_t number) {
  if (number < 0 || number > max_number) {
    throw std::domain_error("Number out of range");
  }

  if (number == 0) {
    return std::string{ones[0]};
  }

  std::string result;

  for (const auto &[value, name] : scales) {
    if (number >= value) {
      append(result, say_chunk(static_cast<int>(number / value)));
      append(result, name);
      number %= value;
    }
  }

  if (number > 0) {
    append(result, say_chunk(static_cast<int>(number)));
  }

  return result;
}

} // namespace say
