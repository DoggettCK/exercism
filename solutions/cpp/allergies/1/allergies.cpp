#include "allergies.h"
#include <map>

namespace allergies {
namespace {
enum class allergen_t {
  eggs = 0,
  peanuts,
  shellfish,
  strawberries,
  tomatoes,
  chocolate,
  pollen,
  cats
};

const std::map<std::string, allergen_t> allergens{
    {"eggs", allergen_t::eggs},
    {"peanuts", allergen_t::peanuts},
    {"shellfish", allergen_t::shellfish},
    {"strawberries", allergen_t::strawberries},
    {"tomatoes", allergen_t::tomatoes},
    {"chocolate", allergen_t::chocolate},
    {"pollen", allergen_t::pollen},
    {"cats", allergen_t::cats},
};

} // namespace
allergy_test::allergy_test(int score) : score_(score) {}

bool allergy_test::is_allergic_to(const std::string &allergen) const {
  return score_ & (1 << static_cast<int>(allergens.at(allergen)));
}

std::unordered_set<std::string> allergy_test::get_allergies() const {
  std::unordered_set<std::string> result_;

  for (const auto &[name, allergen] : allergens) {
    if (is_allergic_to(name)) {
      result_.insert(name);
    }
  }

  return result_;
}

} // namespace allergies
