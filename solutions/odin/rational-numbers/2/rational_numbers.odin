package rational_numbers

import "core:math"

Rational :: struct {
	numerator:   int,
	denominator: int,
}

@(private = "file")
ipow :: proc(base, exp: int) -> int {
	result := 1

	for _ in 0 ..< exp {
		result *= base
	}

	return result
}

@(private = "file")
reciprocal :: proc(r: Rational) -> Rational {
	return {r.denominator, r.numerator}
}

reduce :: proc(a: Rational) -> Rational {
	g := math.gcd(a.numerator, a.denominator)

	if a.denominator < 0 {
		g = -g
	}

	return Rational{a.numerator / g, a.denominator / g}
}

abs :: proc(a: Rational) -> Rational {
	r := reduce(a)

	return {math.abs(r.numerator), r.denominator}
}

add :: proc(a, b: Rational) -> Rational {
	return reduce(
		{
			numerator = a.numerator * b.denominator + b.numerator * a.denominator,
			denominator = a.denominator * b.denominator,
		},
	)
}

div :: proc(a, b: Rational) -> Rational {
	return mul(a, reciprocal(b))
}

exprational :: proc(a: Rational, power: int) -> Rational {
	base := a if power >= 0 else reciprocal(a)
	n := math.abs(power)

	return reduce({ipow(base.numerator, n), ipow(base.denominator, n)})
}

expreal :: proc(x: f64, a: Rational) -> f64 {
	return math.pow(x, f64(a.numerator) / f64(a.denominator))
}

mul :: proc(a, b: Rational) -> Rational {
	return reduce(
		{numerator = a.numerator * b.numerator, denominator = a.denominator * b.denominator},
	)
}

sub :: proc(a, b: Rational) -> Rational {
	return add(a, {-b.numerator, b.denominator})
}
