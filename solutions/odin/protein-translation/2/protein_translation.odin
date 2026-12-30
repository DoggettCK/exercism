package protein_translation

Codon :: enum {
	Unknown,
	Stop,
	Protein,
}

// proteins returns the list of aminoacid associated with the rna_strand.
// The second parameter indicates if the translation was successful.
proteins :: proc(rna_strand: string) -> ([]string, bool) {
	result := make([dynamic]string, 0, len(rna_strand) / 3)

	loop: for i := 0; i < len(rna_strand); i += 3 {
		end := min(i + 3, len(rna_strand))
		protein, kind := translate(rna_strand[i:end])

		switch kind {
		case .Stop:
			break loop
		case .Unknown:
			delete(result)
			return nil, false
		case .Protein:
			append(&result, protein)
		}
	}

	return result[:], true
}

@(private = "file")
translate :: proc(codon: string) -> (protein: string, kind: Codon) {
	switch codon {
	case "AUG":
		return "Methionine", .Protein
	case "UUU", "UUC":
		return "Phenylalanine", .Protein
	case "UUA", "UUG":
		return "Leucine", .Protein
	case "UCU", "UCC", "UCA", "UCG":
		return "Serine", .Protein
	case "UAU", "UAC":
		return "Tyrosine", .Protein
	case "UGU", "UGC":
		return "Cysteine", .Protein
	case "UGG":
		return "Tryptophan", .Protein
	case "UAA", "UAG", "UGA":
		return "", .Stop
	case:
		return "", .Unknown
	}
}
