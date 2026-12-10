#pragma once

#include <string>
#include <vector>

namespace lasagna_master {

struct amount {
  int noodles;
  double sauce;
};

int preparationTime(const std::vector<std::string> layers,
                    int time_per_layer = 2);

amount quantities(const std::vector<std::string> layers);
void addSecretIngredient(std::vector<std::string> &ingredients,
                         const std::string secret_ingredient);

void addSecretIngredient(std::vector<std::string> &ingredients,
                         const std::vector<std::string> secret_ingredients);

std::vector<double> scaleRecipe(const std::vector<double> recipe,
                                double portions);
} // namespace lasagna_master
