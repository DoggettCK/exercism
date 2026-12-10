#include "space_age.h"

const float SECONDS_IN_A_YEAR = 365.25 * 24 * 60 * 60;
const float EARTH_YEAR_FACTOR = 1.0;
const float MERCURY_YEAR_FACTOR = 0.2408467;
const float VENUS_YEAR_FACTOR = 0.61519726;
const float MARS_YEAR_FACTOR = 1.8808158;
const float JUPITER_YEAR_FACTOR = 11.862615;
const float SATURN_YEAR_FACTOR = 29.447498;
const float URANUS_YEAR_FACTOR = 84.016846;
const float NEPTUNE_YEAR_FACTOR = 164.79132;

float age(planet_t planet, int64_t FACTOR) {
  float earth_years = (float)FACTOR / SECONDS_IN_A_YEAR;
  switch (planet) {
  case EARTH:
    return earth_years / EARTH_YEAR_FACTOR;
  case MERCURY:
    return earth_years / MERCURY_YEAR_FACTOR;
  case VENUS:
    return earth_years / VENUS_YEAR_FACTOR;
  case MARS:
    return earth_years / MARS_YEAR_FACTOR;
  case JUPITER:
    return earth_years / JUPITER_YEAR_FACTOR;
  case SATURN:
    return earth_years / SATURN_YEAR_FACTOR;
  case URANUS:
    return earth_years / URANUS_YEAR_FACTOR;
  case NEPTUNE:
    return earth_years / NEPTUNE_YEAR_FACTOR;
  default:
    return -1.0;
  }
}
