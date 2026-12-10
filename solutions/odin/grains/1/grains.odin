package grains

Error :: enum {
	None = 0,
	InvalidSquare,
	Unimplemented,
}

@(private = "file")
ipow :: proc(base: u128, exp: int) -> u128 {
	result: u128 = 1

	for _ in 0 ..< exp {
		result *= base
	}

	return result
}

// Returns the number of grains on the specified square.
square :: proc(n: int) -> (u64, Error) {
	if n < 1 || n > 64 {
		return 0, .InvalidSquare
	}

	return u64(ipow(2, n - 1)), .None
}

// Returns the total number on all squares
total :: proc() -> (u64, Error) {
	return u64(ipow(2, 64) - 1), .None
}
