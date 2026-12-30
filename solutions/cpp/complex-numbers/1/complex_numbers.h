#pragma once

namespace complex_numbers {

class Complex {
public:
  Complex(double real, double imaginary) : real_(real), imag_(imaginary) {}
  Complex(double real) : real_(real), imag_(0.0) {}

  double real() const { return real_; }
  double imag() const { return imag_; }

  double abs() const;
  Complex exp() const;
  Complex conj() const;

private:
  double real_;
  double imag_;
};

Complex operator+(const Complex &lhs, const Complex &rhs);
Complex operator-(const Complex &lhs, const Complex &rhs);
Complex operator*(const Complex &lhs, const Complex &rhs);
Complex operator/(const Complex &lhs, const Complex &rhs);

} // namespace complex_numbers
