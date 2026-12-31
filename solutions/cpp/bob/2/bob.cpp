#include "bob.h"

#include <algorithm>
#include <cctype>

namespace {
// Taking unsigned char avoids undefined behavior when passing negative chars
bool is_upper(unsigned char c) { return std::isupper(c); }
bool is_lower(unsigned char c) { return std::islower(c); }
} // namespace

namespace bob {

std::string hey(std::string const &statement) {
  auto const last = statement.find_last_not_of(" \t\n\v\f\r");
  if (last == std::string::npos) {
    return "Fine. Be that way!";
  }

  bool const is_question = statement[last] == '?';
  bool const is_shouting =
      std::any_of(statement.begin(), statement.end(), is_upper) &&
      std::none_of(statement.begin(), statement.end(), is_lower);

  if (is_shouting && is_question) {
    return "Calm down, I know what I'm doing!";
  }

  if (is_shouting) {
    return "Whoa, chill out!";
  }

  if (is_question) {
    return "Sure.";
  }

  return "Whatever.";
}

} // namespace bob
