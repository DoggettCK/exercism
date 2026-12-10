#pragma once

namespace space_age {

class space_age {
public:
  explicit space_age(long seconds);

  long seconds() const;
  double on_earth() const;
  double on_jupiter() const;
  double on_mars() const;
  double on_mercury() const;
  double on_neptune() const;
  double on_saturn() const;
  double on_uranus() const;
  double on_venus() const;

private:
  long seconds_;
};

} // namespace space_age
