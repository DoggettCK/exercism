#include "space_age.h"
#include <stddef.h>

const float SECONDS_PER_EARTH_YEAR = 365.25 * 24 * 60 * 60;

static const double ORBITAL_PERIOD_IN_EARTH_YEARS[] = {
    [MERCURY] = 0.2408467, [VENUS] = 0.61519726,  [EARTH] = 1.0,
    [MARS] = 1.8808158,    [JUPITER] = 11.862615, [SATURN] = 29.447498,
    [URANUS] = 84.016846,  [NEPTUNE] = 164.79132,

};

#define PLANET_COUNT                                                           \
  (sizeof(ORBITAL_PERIOD_IN_EARTH_YEARS) /                                     \
   sizeof(ORBITAL_PERIOD_IN_EARTH_YEARS[0]))

float age(planet_t planet, int64_t seconds) {
  if ((size_t)planet >= PLANET_COUNT) {
    return -1.0;
  }

  double earth_years = seconds / SECONDS_PER_EARTH_YEAR;
  return (float)(earth_years / ORBITAL_PERIOD_IN_EARTH_YEARS[planet]);
}
