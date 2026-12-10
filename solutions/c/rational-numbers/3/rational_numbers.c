#include "rational_numbers.h"
#include <math.h>
#include <stdlib.h>

static int gcd(int a, int b) {
  a = abs(a);
  b = abs(b);

  while (b != 0) {
    int t = b;
    b = a % b;
    a = t;
  }

  return a;
}

static int ipow(int base, int exp) {
  int result = 1;

  while (exp-- > 0) {
    result *= base;
  }

  return result;
}

static rational_t negate(rational_t r) {
  return (rational_t){-r.numerator, r.denominator};
}

static rational_t reciprocal(rational_t r) {
  return (rational_t){r.denominator, r.numerator};
}

rational_t reduce(rational_t r) {
  int g = gcd(r.numerator, r.denominator);

  if (r.denominator < 0) {
    g = -g;
  }

  return (rational_t){r.numerator / g, r.denominator / g};
}

rational_t add(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.denominator + b.numerator * a.denominator,
      a.denominator * b.denominator,
  });
}

rational_t subtract(rational_t a, rational_t b) { return add(a, negate(b)); }

rational_t multiply(rational_t a, rational_t b) {
  return reduce((rational_t){
      a.numerator * b.numerator,
      a.denominator * b.denominator,
  });
}

rational_t divide(rational_t a, rational_t b) {
  return multiply(a, reciprocal(b));
}

rational_t absolute(rational_t r) {
  r = reduce(r);

  return (rational_t){abs(r.numerator), abs(r.denominator)};
}

rational_t exp_rational(rational_t r, int16_t n) {
  if (n < 0) {
    r = reciprocal(r);
    n = -n;
  }

  return reduce((rational_t){
      ipow(r.numerator, n),
      ipow(r.denominator, n),
  });
}

float exp_real(int16_t x, rational_t r) {
  return pow(x, (float)r.numerator / r.denominator);
}
