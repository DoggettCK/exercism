#include "phone_number.h"

#include <cctype>

namespace phone_number {
namespace {
std::string parse_number(const std::string &number) {
  std::string digits;

  for (char c : number) {
    if (std::isdigit(c)) {
      digits += c;
    }
  }

  if (digits.length() == 11 && digits[0] == '1') {
    digits = digits.substr(1);
  }

  if (digits.length() != 10) {
    throw std::domain_error("Invalid phone number");
  }

  if (digits.substr(0, 1) == "0" || digits.substr(0, 1) == "1") {
    throw std::domain_error("Invalid area code");
  }

  if (digits.substr(3, 1) == "0" || digits.substr(3, 1) == "1") {
    throw std::domain_error("Invalid exchange code");
  }

  return digits;
}
} // namespace

phone_number::phone_number(const std::string &number) {
  number_ = parse_number(number);
}

std::string phone_number::number() const { return number_; }
std::string phone_number::area_code() const { return number_.substr(0, 3); }
std::string phone_number::exchange_code() const { return number_.substr(3, 3); }
std::string phone_number::subscriber_number() const {
  return number_.substr(6, 4);
}

} // namespace phone_number
