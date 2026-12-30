#include "clock.h"

namespace date_independent {

clock clock::at(int hour, int minute) { return clock{hour, 0}.plus(minute); }

clock clock::plus(int minutes) {
  int total_minutes = hour_ * 60 + minute_ + minutes;
  total_minutes = (total_minutes % (24 * 60) + (24 * 60)) %
                  (24 * 60); // Handle negative values
  return clock{total_minutes / 60, total_minutes % 60};
}

clock::operator std::string() const {
  char buffer[6];
  snprintf(buffer, sizeof(buffer), "%02d:%02d", hour_, minute_);
  return std::string(buffer);
}
} // namespace date_independent
