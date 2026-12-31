#include "food_chain.h"

#include <cstddef>
#include <sstream>
#include <string_view>

namespace food_chain {
namespace {
struct Animal {
  std::string_view name;
  std::string_view reaction;
  std::string_view suffix;
};

constexpr std::string_view closer =
    "I don't know why she swallowed the fly. Perhaps she'll die.";

constexpr Animal animals[] = {
    {"fly", "", ""},
    {"spider", "It wriggled and jiggled and tickled inside her.",
     " that wriggled and jiggled and tickled inside her"},
    {"bird", "How absurd to swallow a bird!", ""},
    {"cat", "Imagine that, to swallow a cat!", ""},
    {"dog", "What a hog, to swallow a dog!", ""},
    {"goat", "Just opened her throat and swallowed a goat!", ""},
    {"cow", "I don't know how she swallowed a cow!", ""},
    {"horse", "She's dead, of course!", ""}};

constexpr int min_verse = 1;
constexpr int max_verse = static_cast<int>(std::size(animals));
} // namespace

std::string verse(int verse_number) {
  std::ostringstream out;

  int animal_index = verse_number - 1;
  const Animal &animal = animals[animal_index];
  bool is_last = (verse_number == max_verse);

  out << "I know an old lady who swallowed a " << animal.name << ".\n";

  if (!animal.reaction.empty()) {
    out << animal.reaction << "\n";
  }

  if (is_last) {
    return out.str();
  }

  for (int i = animal_index; i > 0; --i) {
    const Animal &current = animals[i];
    const Animal &previous = animals[i - 1];

    out << "She swallowed the " << current.name << " to catch the "
        << previous.name << previous.suffix << ".\n";
  }

  out << closer << "\n";

  return out.str();
}

std::string verses(int start_verse, int end_verse) {
  std::ostringstream out;

  for (int i = start_verse; i <= end_verse; ++i) {
    out << verse(i) << "\n";
  }

  return out.str();
}

std::string sing() { return verses(min_verse, max_verse); }

} // namespace food_chain
