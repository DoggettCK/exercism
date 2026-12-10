package hamming

Error :: enum {
	None,
	UnequalLengths,
	Unimplemented,
}

distance :: proc(strand1, strand2: string) -> (int, Error) {
	l := len(strand1)

	if l != len(strand2) {
		return 0, .UnequalLengths
	}

	count := 0

	for i := 0; i < l; i += 1 {
		if strand1[i] != strand2[i] {
			count += 1
		}
	}

	return count, .None
}
