package nucleotide_count

Nucleotide :: enum {
	A,
	C,
	G,
	T,
}

Histogram :: [Nucleotide]int

nucleotide_counts :: proc(dna: string) -> (histogram: Histogram, valid: bool) {
	for r in dna {
		nucleotide, is_valid := rune_to_nucleotide(r)

		if !is_valid {
			return histogram, false
		}

		histogram[nucleotide] += 1
	}

	return histogram, true
}

@(private = "file")
rune_to_nucleotide :: proc(r: rune) -> (nucleotide: Nucleotide, valid: bool) {
	switch r {
	case 'A':
		return .A, true
	case 'C':
		return .C, true
	case 'G':
		return .G, true
	case 'T':
		return .T, true
	case:
		// nucleotide won't matter because it'll return false
		return .A, false
	}
}
