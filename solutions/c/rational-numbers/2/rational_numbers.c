#include "rational_numbers.h"
#include <math.h>
#include <stdlib.h>

rational_t add(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.denominator + b.numerator * a.denominator,
      a.denominator * b.denominator,
  });
}

rational_t subtract(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.denominator - b.numerator * a.denominator,
      a.denominator * b.denominator,
  });
}

rational_t multiply(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.numerator,
      a.denominator * b.denominator,
  });
}

rational_t divide(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.denominator,
      a.denominator * b.numerator,
  });
}

rational_t absolute(rational_t r) {
  return reduce((rational_t){
      abs(r.numerator),
      abs(r.denominator),
  });
}

rational_t exp_rational(rational_t r, int16_t n) {
  if (n == 0) {
    return (rational_t){1, 1};
  }

  if (n > 0) {
    return reduce((rational_t){
        (int)(pow(r.numerator, n)),
        (int)(pow(r.denominator, n)),
    });
  }

  return reduce((rational_t){
      (int)(pow(r.denominator, -n)),
      (int)(pow(r.numerator, -n)),
  });
}

float exp_real(int16_t x, rational_t r) {
  return pow(x, (float)r.numerator / r.denominator);
}

rational_t reduce(rational_t r) {
  if (r.numerator == 0) {
    return (rational_t){0, 1};
  }

  int a = abs(r.numerator);
  int b = abs(r.denominator);

  while (b != 0) {
    int t = b;
    b = a % b;
    a = t;
  }

  int gcd = a;

  if (r.denominator < 0) {
    gcd = -gcd;
  }

  return (rational_t){
      r.numerator / gcd,
      r.denominator / gcd,
  };
}
