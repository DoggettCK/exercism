#include "robot_simulator.h"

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

robot_direction_t turn_left(robot_direction_t direction) {
  switch (direction) {
  case DIRECTION_NORTH:
    return DIRECTION_WEST;
  case DIRECTION_WEST:
    return DIRECTION_SOUTH;
  case DIRECTION_SOUTH:
    return DIRECTION_EAST;
  case DIRECTION_EAST:
    return DIRECTION_NORTH;
  default:
    return DIRECTION_DEFAULT;
  }
}

robot_direction_t turn_right(robot_direction_t direction) {
  switch (direction) {
  case DIRECTION_NORTH:
    return DIRECTION_EAST;
  case DIRECTION_EAST:
    return DIRECTION_SOUTH;
  case DIRECTION_SOUTH:
    return DIRECTION_WEST;
  case DIRECTION_WEST:
    return DIRECTION_NORTH;
  default:
    return DIRECTION_DEFAULT;
  }
}

robot_position_t move_forward(robot_position_t position,
                              robot_direction_t direction) {
  switch (direction) {
  case DIRECTION_NORTH:
    position.y += 1;
    break;
  case DIRECTION_EAST:
    position.x += 1;
    break;
  case DIRECTION_SOUTH:
    position.y -= 1;
    break;
  case DIRECTION_WEST:
    position.x -= 1;
    break;
  default:
    break;
  }
  return position;
}

void robot_move(robot_status_t *robot, const char *commands) {
  for (const char *command = commands; *command != '\0'; command++) {
    switch (*command) {
    case 'L':
      robot->direction = turn_left(robot->direction);
      break;
    case 'R':
      robot->direction = turn_right(robot->direction);
      break;
    case 'A':
      robot->position = move_forward(robot->position, robot->direction);
      break;
    }
  }
}
