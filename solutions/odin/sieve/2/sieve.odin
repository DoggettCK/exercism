package sieve

primes :: proc(limit: int, allocator := context.allocator) -> []int {
	composite := make([]bool, limit + 1, allocator = context.temp_allocator)
	out: [dynamic]int

	for i in 2 ..= limit {
		if composite[i] {
			continue
		}

		append(&out, i)
		for j := i * i; j <= limit; j += i {
			composite[j] = true
		}
	}

	shrink(&out)
	return out[:]
}
