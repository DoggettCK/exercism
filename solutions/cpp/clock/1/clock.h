#pragma once

#include <string>

namespace date_independent {
class clock {
public:
  clock(int hour, int minute) : hour_{hour}, minute_{minute} {}
  static clock at(int hour, int minute);
  clock plus(int minutes);

  operator std::string() const;

  bool operator==(const clock &other) const {
    return hour_ == other.hour_ && minute_ == other.minute_;
  }

  bool operator!=(const clock &other) const { return !(*this == other); }

private:
  int hour_;
  int minute_;
};

} // namespace date_independent
