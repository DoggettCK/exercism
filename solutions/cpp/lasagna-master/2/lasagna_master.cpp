#include "lasagna_master.h"

#include <algorithm>

namespace lasagna_master {
namespace {
constexpr int noodles_per_layer{50};
constexpr double sauce_per_layer{0.2};
constexpr double base_portions{2.0};
} // namespace

int preparationTime(const std::vector<std::string> layers, int time_per_layer) {
  return layers.size() * time_per_layer;
}

amount quantities(const std::vector<std::string> layers) {
  amount result{};
  for (const auto &layer : layers) {
    if (layer == "noodles") {
      result.noodles += noodles_per_layer;
    } else if (layer == "sauce") {
      result.sauce += sauce_per_layer;
    }
  }
  return result;
}

void addSecretIngredient(std::vector<std::string> &ingredients,
                         const std::string secret_ingredient) {
  ingredients.back() = secret_ingredient;
}

void addSecretIngredient(std::vector<std::string> &ingredients,
                         const std::vector<std::string> secret_ingredients) {
  addSecretIngredient(ingredients, secret_ingredients.back());
}

std::vector<double> scaleRecipe(const std::vector<double> recipe,
                                double portions) {
  const double factor{portions / base_portions};
  std::vector<double> scaled(recipe.size());

  std::transform(recipe.begin(), recipe.end(), scaled.begin(),
                 [factor](double quantity) { return quantity * factor; });

  return scaled;
}
} // namespace lasagna_master
