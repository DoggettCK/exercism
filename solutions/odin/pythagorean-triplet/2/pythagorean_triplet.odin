package pythagorean_triplet

Triplet :: struct {
	a, b, c: int,
}

triplets_with_sum :: proc(n: int) -> []Triplet {
	if n <= 0 {
		return nil
	}

	triplets := make([dynamic]Triplet)

	for a in 1 ..= n / 3 {
		b := (n * n - 2 * n * a) / (2 * (n - a))
		c := n - a - b

		if a >= b {
			break
		}

		if a * a + b * b == c * c {
			append(&triplets, Triplet{a, b, c})
		}
	}

	return triplets[:]
}
