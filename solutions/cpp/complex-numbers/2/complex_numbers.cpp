#include "complex_numbers.h"

#include <cmath>

namespace complex_numbers {
double Complex::abs(void) const { return std::hypot(real_, imag_); }

Complex Complex::conj(void) const { return {real_, -imag_}; }

Complex Complex::exp(void) const {
  double magnitude = std::exp(real_);

  return {magnitude * std::cos(imag_), magnitude * std::sin(imag_)};
}

Complex operator+(const Complex &lhs, const Complex &rhs) {
  return {lhs.real() + rhs.real(), lhs.imag() + rhs.imag()};
}

Complex operator-(const Complex &lhs, const Complex &rhs) {
  return {lhs.real() - rhs.real(), lhs.imag() - rhs.imag()};
}

Complex operator*(const Complex &lhs, const Complex &rhs) {
  return {lhs.real() * rhs.real() - lhs.imag() * rhs.imag(),
          lhs.real() * rhs.imag() + lhs.imag() * rhs.real()};
}

Complex operator/(const Complex &lhs, const Complex &rhs) {
  double denominator = rhs.real() * rhs.real() + rhs.imag() * rhs.imag();

  return {(lhs.real() * rhs.real() + lhs.imag() * rhs.imag()) / denominator,
          (lhs.imag() * rhs.real() - lhs.real() * rhs.imag()) / denominator};
}

} // namespace complex_numbers
