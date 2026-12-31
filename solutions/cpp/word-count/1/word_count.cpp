#include "word_count.h"
#include <cstring>

namespace word_count {
namespace {
std::string_view trim_quotes(std::string_view word) {
  if (word.front() == '\'' && word.back() == '\'') {
    return word.substr(1, word.size() - 2);
  }

  return word;
}
} // namespace
std::map<std::string, int> words(std::string const &input) {
  std::map<std::string, int> result;
  std::string working = input;
  std::string word;

  working = trim_quotes(working);

  for (char c : working) {
    if (std::isalnum(c) || c == '\'') {
      word += std::tolower(c);
    } else if (!word.empty()) {
      word = trim_quotes(word);

      ++result[word];
      word.clear();
    }
  }

  if (!word.empty()) {
    word = trim_quotes(word);

    ++result[word];
  }

  return result;
}
} // namespace word_count
