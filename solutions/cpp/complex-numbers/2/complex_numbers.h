#pragma once

namespace complex_numbers {

class Complex {
public:
  // Deliberately not explicit to allow implicit double->Complex conversion
  Complex(double real, double imag = 0.0) : real_(real), imag_(imag) {}

  constexpr double real() const { return real_; }
  constexpr double imag() const { return imag_; }

  double abs() const;
  Complex conj() const;
  Complex exp() const;

private:
  double real_;
  double imag_;
};

Complex operator+(const Complex &lhs, const Complex &rhs);
Complex operator-(const Complex &lhs, const Complex &rhs);
Complex operator*(const Complex &lhs, const Complex &rhs);
Complex operator/(const Complex &lhs, const Complex &rhs);

} // namespace complex_numbers
