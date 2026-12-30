#include "beer_song.h"

#include <sstream>

namespace beer_song {
namespace {
std::string pluralize(unsigned int n, const std::string &singular,
                      const std::string &plural) {
  return n == 1 ? singular : plural;
}
} // namespace

std::string verse(unsigned int n) {
  std::ostringstream out;

  if (n > 0) {
    out << n << pluralize(n, " bottle", " bottles") << " of beer on the wall, "
        << n << pluralize(n, " bottle", " bottles") << " of beer.\n";

    out << "Take " << pluralize(n, "it", "one") << " down and pass it around, ";

    if (n - 1 > 0) {
      out << n - 1 << pluralize(n - 1, " bottle", " bottles")
          << " of beer on the wall.\n";
    } else {
      out << "no more bottles of beer on the wall.\n";
    }
  } else {
    out << "No more bottles of beer on the wall, no more bottles of beer."
        << std::endl;
    out << "Go to the store and buy some more, 99 bottles of beer on the wall."
        << std::endl;
  }

  return out.str();
}

std::string sing(unsigned int start) { return sing(start, 0); }

std::string sing(unsigned int start, unsigned int end) {
  std::ostringstream out;
  unsigned int n = start;

  out << verse(n);
  while (n > end) {
    --n;
    out << '\n' << verse(n);
  }

  return out.str();
}

} // namespace beer_song
