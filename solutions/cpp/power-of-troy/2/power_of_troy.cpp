#include "power_of_troy.h"

#include <utility>

namespace troy {
void give_new_artifact(human &owner, std::string artifact_name) {
  owner.possession = std::make_unique<artifact>(std::move(artifact_name));
}

void exchange_artifacts(std::unique_ptr<artifact> &a,
                        std::unique_ptr<artifact> &b) {
  a.swap(b);
}
void manifest_power(human &owner, std::string effect) {
  owner.own_power = std::make_shared<power>(std::move(effect));
}

void use_power(human &caster, human &target) {
  target.influenced_by = caster.own_power;
}

long power_intensity(const human &owner) { return owner.own_power.use_count(); }

} // namespace troy
