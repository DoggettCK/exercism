#include "triangle.h"

static bool is_triangle(triangle_t t) {
  return t.a + t.b > t.c && t.a + t.c > t.b && t.b + t.c > t.a;
}

bool is_equilateral(triangle_t t) {
  return is_triangle(t) && t.a == t.b && t.b == t.c;
}

bool is_scalene(triangle_t t) { return is_triangle(t) && !is_isosceles(t); }

bool is_isosceles(triangle_t t) {
  return is_triangle(t) && (t.a == t.b || t.b == t.c || t.a == t.c);
}
