package collatz_conjecture

// Returns the number of steps to get to a value of 1.
steps :: proc(start: int) -> (result: int, ok: bool) {
	start := start

	if start <= 0 {
		return
	}

	for start != 1 {
		if start % 2 == 0 {
			start /= 2
		} else {
			start = 3 * start + 1
		}
		result += 1
	}

	ok = true

	return
}
