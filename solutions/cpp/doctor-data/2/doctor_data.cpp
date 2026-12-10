#include "doctor_data.h"

#include <utility>

namespace heaven {
Vessel::Vessel(std::string name, int generation,
               star_map::System current_system)
    : name(std::move(name)), generation(generation),
      current_system(current_system) {}

Vessel Vessel::replicate(std::string new_name) const {
  return {std::move(new_name), generation + 1, current_system};
}

void Vessel::make_buster() { ++busters; }

bool Vessel::shoot_buster() {
  if (busters <= 0) {
    return false;
  }

  --busters;

  return true;
}

bool in_the_same_system(const Vessel &v1, const Vessel &v2) {
  return v1.current_system == v2.current_system;
}

std::string get_older_bob(const Vessel &v1, const Vessel &v2) {
  return v1.generation < v2.generation ? v1.name : v2.name;
}
} // namespace heaven
