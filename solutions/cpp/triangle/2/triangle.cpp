#include "triangle.h"

#include <algorithm>
#include <array>
#include <stdexcept>

namespace triangle {
flavor kind(double a, double b, double c) {
  std::array<double, 3> sides = {a, b, c};
  std::sort(sides.begin(), sides.end());
  const auto [x, y, z] = sides;

  if (x <= 0) {
    throw std::domain_error("Sides must be positive");
  }
  if (x + y <= z) {
    throw std::domain_error("Triangle inequality violated");
  }

  if (x == z) {
    return flavor::equilateral;
  }
  if (x == y || y == z) {
    return flavor::isosceles;
  }
  return flavor::scalene;
}
} // namespace triangle
