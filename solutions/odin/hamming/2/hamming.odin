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

	for i in 0 ..< len(strand1) {
		if strand1[i] != strand2[i] {
			count += 1
		}
	}

	return count, .None
}
