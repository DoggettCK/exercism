#include "triangle.h"

static bool violates_triangle_inequality(triangle_t t) {
  return (t.a + t.b <= t.c) || (t.a + t.c <= t.b) || (t.b + t.c <= t.a);
}

bool is_equilateral(triangle_t t) {
  if (violates_triangle_inequality(t)) {
    return false;
  }
  return t.a == t.b && t.b == t.c && t.a != 0;
}

bool is_scalene(triangle_t t) {
  if (violates_triangle_inequality(t)) {
    return false;
  }
  return t.a != t.b && t.b != t.c && t.a != t.c;
}

bool is_isosceles(triangle_t t) {
  if (violates_triangle_inequality(t)) {
    return false;
  }
  return t.a == t.b || t.b == t.c || t.a == t.c;
}
