#include "robot_simulator.h"

static const robot_position_t steps[DIRECTION_MAX] = {
    [DIRECTION_NORTH] = {.x = 0, .y = 1},
    [DIRECTION_EAST] = {.x = 1, .y = 0},
    [DIRECTION_SOUTH] = {.x = 0, .y = -1},
    [DIRECTION_WEST] = {.x = -1, .y = 0},
};

robot_status_t robot_create(robot_direction_t direction, int x, int y) {
  return (robot_status_t){
      .direction = direction,
      .position =
          {
              .x = x,
              .y = y,
          },
  };
}

void robot_move(robot_status_t *robot, const char *commands) {
  for (; *commands; commands++) {
    switch (*commands) {
    case 'L':
      robot->direction = (robot->direction + DIRECTION_MAX - 1) % DIRECTION_MAX;
      break;
    case 'R':
      robot->direction = (robot->direction + 1) % DIRECTION_MAX;
      break;
    case 'A':
      robot->position.x += steps[robot->direction].x;
      robot->position.y += steps[robot->direction].y;
      break;
    }
  }
}
