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

space_age::space_age(long seconds) : seconds_(seconds) {}
long space_age::seconds() const { return seconds_; }

double age_on_planet(long seconds, double planet_year_in_earth_years) {
  return seconds / (EARTH_YEAR_IN_SECONDS * planet_year_in_earth_years);
}

double space_age::on_earth() const { return age_on_planet(seconds_, 1.0); }
double space_age::on_jupiter() const {
  return age_on_planet(seconds_, JUPITER_YEAR_IN_EARTH_YEARS);
}
double space_age::on_mars() const {
  return age_on_planet(seconds_, MARS_YEAR_IN_EARTH_YEARS);
}
double space_age::on_mercury() const {
  return age_on_planet(seconds_, MERCURY_YEAR_IN_EARTH_YEARS);
}
double space_age::on_neptune() const {
  return age_on_planet(seconds_, NEPTUNE_YEAR_IN_EARTH_YEARS);
}
double space_age::on_saturn() const {
  return age_on_planet(seconds_, SATURN_YEAR_IN_EARTH_YEARS);
}
double space_age::on_uranus() const {
  return age_on_planet(seconds_, URANUS_YEAR_IN_EARTH_YEARS);
}
double space_age::on_venus() const {
  return age_on_planet(seconds_, VENUS_YEAR_IN_EARTH_YEARS);
}

} // namespace space_age
