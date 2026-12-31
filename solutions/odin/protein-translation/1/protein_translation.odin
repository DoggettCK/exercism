package protein_translation

// proteins returns the list of aminoacid associated with the rna_strand.
// The second parameter indicates if the translation was successful.
proteins :: proc(rna_strand: string) -> ([]string, bool) {
	result := make([dynamic]string, 0, len(rna_strand) / 3)

	loop: for i := 0; i < len(rna_strand); i += 3 {
		end := min(i + 3, len(rna_strand))

		switch rna_strand[i:end] {
		case "AUG":
			append(&result, "Methionine")
		case "UUU", "UUC":
			append(&result, "Phenylalanine")
		case "UUA", "UUG":
			append(&result, "Leucine")
		case "UCU", "UCC", "UCA", "UCG":
			append(&result, "Serine")
		case "UAU", "UAC":
			append(&result, "Tyrosine")
		case "UGU", "UGC":
			append(&result, "Cysteine")
		case "UGG":
			append(&result, "Tryptophan")
		case "UAA", "UAG", "UGA":
			break loop
		case:
			return result[:], false

		}
	}

	return result[:], true
}
