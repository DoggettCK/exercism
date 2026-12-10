pub fn translate(rna: &str) -> Option<Vec<&str>> {
    rna.as_bytes()
        .chunks(3)
        .map_while(|codon| match codon {
            b"AUG" => Some(Some("Methionine")),
            b"UUU" | b"UUC" => Some(Some("Phenylalanine")),
            b"UUA" | b"UUG" => Some(Some("Leucine")),
            b"UCU" | b"UCC" | b"UCA" | b"UCG" => Some(Some("Serine")),
            b"UAU" | b"UAC" => Some(Some("Tyrosine")),
            b"UGU" | b"UGC" => Some(Some("Cysteine")),
            b"UGG" => Some(Some("Tryptophan")),
            b"UAA" | b"UAG" | b"UGA" => None, // Stop codons, end iteration
            _ => Some(None),                  // Invalid but keep for collect
        })
        .collect()
}
