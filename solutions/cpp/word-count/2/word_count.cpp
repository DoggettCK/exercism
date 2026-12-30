#include "word_count.h"

#include <cctype>
#include <string_view>

namespace word_count {
namespace {
std::string_view trim_quotes(std::string_view word) {
  auto const first = word.find_first_not_of('\'');

  if (first == std::string_view::npos) {
    return {};
  }

  auto const last = word.find_last_not_of('\'');
  return word.substr(first, last - first + 1);
}
} // namespace

std::map<std::string, int> words(std::string const &input) {
  std::map<std::string, int> result;
  std::string word;

  auto flush = [&] {
    if (auto const trimmed = trim_quotes(word); !trimmed.empty()) {
      ++result[std::string{trimmed}];
    }
    word.clear();
  };

  for (unsigned char c : input) {
    if (std::isalnum(c) || c == '\'') {
      word += static_cast<char>(std::tolower(c));
    } else {
      flush();
    }
  }

  flush();

  return result;
}
} // namespace word_count
