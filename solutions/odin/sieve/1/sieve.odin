package sieve

primes :: proc(limit: int) -> []int {
	composite := make([]bool, limit + 1)
	defer delete(composite)
	primes: [dynamic]int

	for i := 2; i <= limit; i += 1 {
		if composite[i] {
			continue
		}

		append(&primes, i)
		for j := i * i; j <= limit; j += i {
			composite[j] = true
		}
	}

	return primes[:]
}
