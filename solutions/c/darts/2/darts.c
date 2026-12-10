#include "darts.h"

#define INNER_RADIUS 1.0
#define MIDDLE_RADIUS 5.0
#define OUTER_RADIUS 10.0

uint8_t score(coordinate_t landing_position) {
  double x = landing_position.x;
  double y = landing_position.y;
  double distance_squared = x * x + y * y;

  if (distance_squared <= INNER_RADIUS * INNER_RADIUS)
    return 10;
  if (distance_squared <= MIDDLE_RADIUS * MIDDLE_RADIUS)
    return 5;
  if (distance_squared <= OUTER_RADIUS * OUTER_RADIUS)
    return 1;
  return 0;
}
