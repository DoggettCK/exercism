#include "phone_number.h"

#include <cctype>
#include <stdexcept>
#include <string_view>

namespace phone_number {
namespace {
constexpr std::string_view allowed_punctuation = "()- .+";

bool is_valid_lead(char digit) { return digit >= '2'; }

std::string parse_number(const std::string &number) {
  std::string digits;

  for (char c : number) {
    if (std::isdigit(static_cast<unsigned char>(c))) {
      digits += c;
    } else if (allowed_punctuation.find(c) == std::string_view::npos) {
      throw std::domain_error("Invalid character in phone number");
    }
  }

  if (digits.length() == 11 && digits.front() == '1') {
    digits.erase(0, 1);
  }

  if (digits.length() != 10) {
    throw std::domain_error("Invalid phone number length");
  }

  if (!is_valid_lead(digits[0])) {
    throw std::domain_error("Invalid area code");
  }

  if (!is_valid_lead(digits[3])) {
    throw std::domain_error("Invalid exchange code");
  }

  return digits;
}
} // namespace

phone_number::phone_number(const std::string &number)
    : number_{parse_number(number)} {}

std::string phone_number::number() const { return number_; }
std::string phone_number::area_code() const { return number_.substr(0, 3); }
std::string phone_number::exchange_code() const { return number_.substr(3, 3); }
std::string phone_number::subscriber_number() const {
  return number_.substr(6, 4);
}

} // namespace phone_number
