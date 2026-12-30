#include "allergies.h"
#include <algorithm>
#include <array>
#include <iterator>
#include <string_view>

namespace allergies {
namespace {

constexpr std::array<std::string_view, 8> allergen_names{
    "eggs",     "peanuts",   "shellfish", "strawberries",
    "tomatoes", "chocolate", "pollen",    "cats",
};

constexpr bool has_bit(unsigned int value, std::size_t bit) {
  return (value >> bit) & 1u;
}
} // namespace

allergy_test::allergy_test(unsigned int score) : score_(score) {}

bool allergy_test::is_allergic_to(const std::string &allergen) const {
  const auto it =
      std::find(allergen_names.begin(), allergen_names.end(), allergen);
  return it != allergen_names.end() &&
         has_bit(score_, std::distance(allergen_names.begin(), it));
}

std::unordered_set<std::string> allergy_test::get_allergies() const {
  std::unordered_set<std::string> result;

  for (std::size_t i = 0; i < allergen_names.size(); ++i) {
    if (has_bit(score_, i)) {
      result.emplace(allergen_names[i]);
    }
  }

  return result;
}

} // namespace allergies
