#include "complex_numbers.h"

#include <cmath>

namespace complex_numbers {
double Complex::abs(void) const {
  return std::sqrt(real_ * real_ + imag_ * imag_);
}

Complex Complex::exp(void) const {
  double exp_real = std::exp(real_);

  return Complex{exp_real * std::cos(imag_), exp_real * std::sin(imag_)};
}

Complex Complex::conj(void) const { return Complex{real_, -imag_}; }

Complex operator+(const Complex &lhs, const Complex &rhs) {
  return Complex{lhs.real() + rhs.real(), lhs.imag() + rhs.imag()};
}
Complex operator-(const Complex &lhs, const Complex &rhs) {
  return Complex{lhs.real() - rhs.real(), lhs.imag() - rhs.imag()};
}
Complex operator*(const Complex &lhs, const Complex &rhs) {
  return Complex{lhs.real() * rhs.real() - lhs.imag() * rhs.imag(),
                 lhs.real() * rhs.imag() + lhs.imag() * rhs.real()};
}
Complex operator/(const Complex &lhs, const Complex &rhs) {
  double denominator = rhs.real() * rhs.real() + rhs.imag() * rhs.imag();
  return Complex{
      (lhs.real() * rhs.real() + lhs.imag() * rhs.imag()) / denominator,
      (lhs.imag() * rhs.real() - lhs.real() * rhs.imag()) / denominator};
}

} // namespace complex_numbers
