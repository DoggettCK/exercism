#include "power_of_troy.h"
#include <memory>

namespace troy {
void give_new_artifact(human &actor, std::string artifact_name) {
  actor.possession = std::make_unique<artifact>(artifact_name);
}

void manifest_power(human &actor, std::string effect) {
  actor.own_power = std::make_shared<power>(effect);
}

void use_power(human &a, human &b) { b.influenced_by = a.own_power; }

int power_intensity(human &actor) { return actor.own_power.use_count(); }

void exchange_artifacts(std::unique_ptr<artifact> &a,
                        std::unique_ptr<artifact> &b) {
  std::swap(a, b);
}

} // namespace troy
