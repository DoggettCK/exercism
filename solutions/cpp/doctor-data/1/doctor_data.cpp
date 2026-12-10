#include "doctor_data.h"

namespace heaven {
Vessel::Vessel(std::string name, int generation,
               star_map::System current_system)
    : name(name), generation(generation), current_system(current_system),
      busters(0) {}

Vessel Vessel::replicate(std::string new_name) const {
  Vessel new_vessel{new_name, generation + 1, current_system};
  return new_vessel;
}

void Vessel::make_buster() {
  if (busters <= 0) {
    busters = 1;
  }
}

bool Vessel::shoot_buster() {
  if (busters > 0) {
    --busters;
    return true;
  }
  return false;
}

bool in_the_same_system(const Vessel &v1, const Vessel &v2) {
  return v1.current_system == v2.current_system;
}

std::string get_older_bob(const Vessel &v1, const Vessel &v2) {
  if (v1.generation < v2.generation) {
    return v1.name;
  } else if (v1.generation > v2.generation) {
    return v2.name;
  } else {
    return "Same generation";
  }
}
} // namespace heaven
