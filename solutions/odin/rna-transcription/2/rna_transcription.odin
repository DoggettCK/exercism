package rna_transcription

import "core:strings"

to_rna :: proc(dna: string) -> (rna: string, ok: bool) {
	sb := strings.builder_make_len_cap(0, len(dna))

	for r in dna {
		complement: rune

		switch r {
		case 'G':
			complement = 'C'
		case 'C':
			complement = 'G'
		case 'T':
			complement = 'A'
		case 'A':
			complement = 'U'
		case:
			strings.builder_destroy(&sb)

			return "", false
		}
		strings.write_rune(&sb, complement)
	}

	return strings.to_string(sb), true
}
