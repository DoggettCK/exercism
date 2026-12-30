#include "clock.h"

#include <cstdio>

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
  char buffer[6];
  std::snprintf(buffer, sizeof(buffer), "%02d:%02d",
                minutes_ / minutes_per_hour, minutes_ % minutes_per_hour);
  return std::string(buffer);
}
} // namespace date_independent
