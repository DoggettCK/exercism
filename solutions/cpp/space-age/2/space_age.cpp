#include "space_age.h"

namespace space_age {
namespace {
constexpr double EARTH_YEAR_IN_SECONDS = 365.25 * 24 * 60 * 60;
constexpr double MERCURY_YEAR_IN_EARTH_YEARS = 0.2408467;
constexpr double VENUS_YEAR_IN_EARTH_YEARS = 0.61519726;
constexpr double MARS_YEAR_IN_EARTH_YEARS = 1.8808158;
constexpr double JUPITER_YEAR_IN_EARTH_YEARS = 11.862615;
constexpr double SATURN_YEAR_IN_EARTH_YEARS = 29.447498;
constexpr double URANUS_YEAR_IN_EARTH_YEARS = 84.016846;
constexpr double NEPTUNE_YEAR_IN_EARTH_YEARS = 164.79132;
} // namespace

space_age::space_age(std::int64_t seconds) : seconds_(seconds) {}

std::int64_t space_age::seconds() const { return seconds_; }

double space_age::on_earth() const {
  return static_cast<double>(seconds_) / EARTH_YEAR_IN_SECONDS;
}

double space_age::on_mercury() const {
  return on_earth() / MERCURY_YEAR_IN_EARTH_YEARS;
}

double space_age::on_venus() const {
  return on_earth() / VENUS_YEAR_IN_EARTH_YEARS;
}

double space_age::on_mars() const {
  return on_earth() / MARS_YEAR_IN_EARTH_YEARS;
}

double space_age::on_jupiter() const {
  return on_earth() / JUPITER_YEAR_IN_EARTH_YEARS;
}

double space_age::on_saturn() const {
  return on_earth() / SATURN_YEAR_IN_EARTH_YEARS;
}

double space_age::on_uranus() const {
  return on_earth() / URANUS_YEAR_IN_EARTH_YEARS;
}

double space_age::on_neptune() const {
  return on_earth() / NEPTUNE_YEAR_IN_EARTH_YEARS;
}
} // namespace space_age
