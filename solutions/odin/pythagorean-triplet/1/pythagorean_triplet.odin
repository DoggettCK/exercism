package pythagorean_triplet

Triplet :: struct {
	a, b, c: int,
}

triplets_with_sum :: proc(n: int) -> []Triplet {
	if n <= 0 {
		return nil
	}

	triplets := make([dynamic]Triplet)

	for a in 1 ..= n {
		for b in a + 1 ..= (n - a) {
			c := n - a - b
			if a * a + b * b == c * c {
				append(&triplets, Triplet{a, b, c})
			}
		}
	}

	return triplets[:]
}
