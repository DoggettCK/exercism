#include "lasagna_master.h"

namespace lasagna_master {

int preparationTime(const std::vector<std::string> layers, int time_per_layer) {
  return layers.size() * time_per_layer;
}

amount quantities(const std::vector<std::string> layers) {
  amount result{0, 0.0};
  for (const auto &layer : layers) {
    if (layer == "noodles") {
      result.noodles += 50;
    } else if (layer == "sauce") {
      result.sauce += 0.2;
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
  ingredients.back() = secret_ingredients.back();
}

std::vector<double> scaleRecipe(const std::vector<double> recipe,
                                double portion) {
  std::vector<double> scaled_recipe;

  for (const auto &ingredient : recipe) {
    scaled_recipe.push_back(ingredient * portion / 2);
  }

  return scaled_recipe;
}

} // namespace lasagna_master
