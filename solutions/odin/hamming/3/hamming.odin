package hamming

Error :: enum {
	None,
	UnequalLengths,
}

distance :: proc(strand1, strand2: string) -> (int, Error) {
	count: int

	if len(strand1) != len(strand2) {
		return count, .UnequalLengths
	}

	bytes1 := transmute([]u8)strand1

	for b, i in bytes1 {
		if b != strand2[i] {
			count += 1
		}
	}

	return count, .None
}
