package rna_transcription

import "core:strings"

to_rna :: proc(dna: string) -> (rna: string, ok: bool) {
	sb := strings.builder_make()

	for r in dna {
		switch r {
		case 'G':
			strings.write_rune(&sb, 'C')
		case 'C':
			strings.write_rune(&sb, 'G')
		case 'T':
			strings.write_rune(&sb, 'A')
		case 'A':
			strings.write_rune(&sb, 'U')
		case:
			strings.builder_destroy(&sb)
			ok = false
			return
		}
	}

	rna = strings.to_string(sb)
	ok = true
	return
}
