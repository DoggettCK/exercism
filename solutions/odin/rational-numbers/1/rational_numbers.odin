package rational_numbers

import "core:math"

Rational :: struct {
	numerator:   int,
	denominator: int,
}

@(private = "file")
gcd :: proc(a, b: int) -> int {
	a, b := math.abs(a), math.abs(b)

	for b != 0 {
		a, b = b, a % b
	}

	return a
}

@(private = "file")
ipow :: proc(base, exp: int) -> int {
	result, e := 1, exp

	for e > 0 {
		result *= base
		e -= 1
	}

	return result
}

@(private = "file")
negate :: proc(r: Rational) -> Rational {
	return Rational{-r.numerator, r.denominator}
}

@(private = "file")
reciprocal :: proc(r: Rational) -> Rational {
	return Rational{r.denominator, r.numerator}
}

abs :: proc(a: Rational) -> Rational {
	r := reduce(a)

	return Rational{math.abs(r.numerator), math.abs(r.denominator)}
}

add :: proc(a: Rational, b: Rational) -> Rational {
	return reduce(
		Rational {
			numerator = a.numerator * b.denominator + b.numerator * a.denominator,
			denominator = a.denominator * b.denominator,
		},
	)
}

div :: proc(a: Rational, b: Rational) -> Rational {
	return mul(a, reciprocal(b))
}

exprational :: proc(a: Rational, power: int) -> Rational {
	r, n := a, power

	if power < 0 {
		r = reciprocal(r)
		n = -n
	}

	return reduce(Rational{numerator = ipow(r.numerator, n), denominator = ipow(r.denominator, n)})
}

expreal :: proc(x: f64, a: Rational) -> f64 {
	return math.pow(x, f64(a.numerator) / f64(a.denominator))
}

mul :: proc(a: Rational, b: Rational) -> Rational {
	return reduce(
		Rational {
			numerator = a.numerator * b.numerator,
			denominator = a.denominator * b.denominator,
		},
	)
}

reduce :: proc(a: Rational) -> Rational {
	g := gcd(a.numerator, a.denominator)

	if a.denominator < 0 {
		g = -g
	}

	return Rational{a.numerator / g, a.denominator / g}
}

sub :: proc(a: Rational, b: Rational) -> Rational {
	return add(a, negate(b))
}
