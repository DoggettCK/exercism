#include "food_chain.h"
#include <sstream>

namespace food_chain {
namespace {
struct Verse {
  std::string name;
  std::string reaction;
  std::string suffix;
};

const std::string wriggle = "wriggled and jiggled and tickled inside her";
const std::string closer =
    "I don't know why she swallowed the fly. Perhaps she'll die.";

const Verse animals[] = {
    {"fly", "", ""},
    {"spider", "It " + wriggle + ".", " that " + wriggle},
    {"bird", "How absurd to swallow a bird!", ""},
    {"cat", "Imagine that, to swallow a cat!", ""},
    {"dog", "What a hog, to swallow a dog!", ""},
    {"goat", "Just opened her throat and swallowed a goat!", ""},
    {"cow", "I don't know how she swallowed a cow!", ""},
    {"horse", "She's dead, of course!", ""}};

constexpr int min_verse = 1;
constexpr int max_verse = 8;
} // namespace

std::string verse(int verse_number) {
  std::ostringstream out;

  int animal_index = verse_number - 1;
  const Verse &animal = animals[animal_index];
  bool is_last = (verse_number == max_verse);

  out << "I know an old lady who swallowed a " << animal.name << ".\n";

  if (!animal.reaction.empty()) {
    out << animal.reaction << "\n";
  }

  if (!is_last) {
    for (int j = animal_index; j > 0; --j) {
      const Verse &current = animals[j];
      const Verse &previous = animals[j - 1];

      out << "She swallowed the " << current.name << " to catch the "
          << previous.name;

      if (!previous.suffix.empty()) {
        out << previous.suffix;
      }

      out << ".\n";
    }

    out << closer << "\n";
  }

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
