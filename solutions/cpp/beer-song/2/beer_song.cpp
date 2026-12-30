#include "beer_song.h"

#include <sstream>

namespace beer_song {
namespace {
std::string bottles(unsigned int n) {
  if (n == 0) {
    return "no more bottles";
  } else if (n == 1) {
    return "1 bottle";
  } else {
    return std::to_string(n) + " bottles";
  }
}
} // namespace

std::string verse(unsigned int n) {
  if (n == 0) {
    return "No more bottles of beer on the wall, no more bottles of beer.\n"
           "Go to the store and buy some more, 99 bottles of beer on the "
           "wall.\n";
  }

  std::ostringstream out;

  out << bottles(n) << " of beer on the wall, " << bottles(n) << " of beer.\n"
      << "Take " << (n == 1 ? "it" : "one") << " down and pass it around, "
      << bottles(n - 1) << " of beer on the wall.\n";

  return out.str();
}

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
