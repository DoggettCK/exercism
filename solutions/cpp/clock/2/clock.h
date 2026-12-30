#pragma once

#include <string>

namespace date_independent {
class clock {
public:
  static clock at(int hour, int minute);
  [[nodiscard]] clock plus(int minutes);

  explicit operator std::string() const;

  bool operator==(const clock &other) const {
    return minutes_ == other.minutes_;
  }

  bool operator!=(const clock &other) const { return !(*this == other); }

private:
  explicit clock(int minutes);

  int minutes_; // always in [0, minutes_per_day)
};

} // namespace date_independent
