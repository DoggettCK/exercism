#pragma once

#include <string>

namespace star_map {
enum class System {
  Sol,
  AlphaCentauri,
  BetaHydri,
  DeltaEridani,
  EpsilonEridani,
  Omicron2Eridani
};
} // namespace star_map

namespace heaven {
class Vessel {
public:
  std::string name;
  int generation;
  star_map::System current_system;
  int busters;

  Vessel(std::string name, int generation,
         star_map::System current_system = star_map::System::Sol);
  Vessel replicate(std::string new_name) const;
  void make_buster();
  bool shoot_buster();
};

bool in_the_same_system(const Vessel &v1, const Vessel &v2);
std::string get_older_bob(const Vessel &v1, const Vessel &v2);
} // namespace heaven
