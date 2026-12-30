#include "clock.h"

#include <iomanip>
#include <sstream>

namespace date_independent {
namespace {
constexpr int minutes_per_hour = 60;
constexpr int minutes_per_day = 24 * minutes_per_hour;

// Shift negative % values into [0, m)
int wrap(int value, int m) { return (value % m + m) % m; }
} // namespace

clock::clock(int minutes) : minutes_{wrap(minutes, minutes_per_day)} {}

clock clock::at(int hour, int minute) {
  return clock{hour * minutes_per_hour + minute};
}

clock clock::plus(int minutes) { return clock{minutes_ + minutes}; }

clock::operator std::string() const {
  std::ostringstream out;

  out << std::setfill('0') << std::setw(2) << (minutes_ / minutes_per_hour)
      << ":" << std::setfill('0') << std::setw(2)
      << (minutes_ % minutes_per_hour);

  return out.str();
}
} // namespace date_independent
