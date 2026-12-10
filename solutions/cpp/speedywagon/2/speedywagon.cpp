#include "speedywagon.h"

namespace speedywagon {
// Please don't change the interface of the uv_light_heuristic function
int uv_light_heuristic(std::vector<int> *data_array) {
  double avg{};
  for (auto element : *data_array) {
    avg += element;
  }
  avg /= data_array->size();
  int uv_index{};
  for (auto element : *data_array) {
    if (element > avg)
      ++uv_index;
  }
  return uv_index;
}

int activity_counter(pillar_men_sensor *sensors, int count) {
  int total{0};

  for (const pillar_men_sensor *it = sensors; it != sensors + count; ++it) {
    total += it->activity;
  }

  return total;
}

bool alarm_control(pillar_men_sensor *sensor) {
  return sensor && sensor->activity > 0;
}

bool connection_check(pillar_men_sensor *sensor) { return sensor != nullptr; }

bool uv_alarm(pillar_men_sensor *sensor) {
  return sensor && uv_light_heuristic(&sensor->data) > sensor->activity;
}
} // namespace speedywagon
