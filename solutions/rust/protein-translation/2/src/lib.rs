enum Codon {
    Protein(&'static str),
    Stop,
    Invalid,
}

fn parse_codon(codon: &[u8]) -> Codon {
    match codon {
        b"AUG" => Codon::Protein("Methionine"),
        b"UUU" | b"UUC" => Codon::Protein("Phenylalanine"),
        b"UUA" | b"UUG" => Codon::Protein("Leucine"),
        b"UCU" | b"UCC" | b"UCA" | b"UCG" => Codon::Protein("Serine"),
        b"UAU" | b"UAC" => Codon::Protein("Tyrosine"),
        b"UGU" | b"UGC" => Codon::Protein("Cysteine"),
        b"UGG" => Codon::Protein("Tryptophan"),
        b"UAA" | b"UAG" | b"UGA" => Codon::Stop,
        _ => Codon::Invalid,
    }
}

pub fn translate(rna: &str) -> Option<Vec<&str>> {
    rna.as_bytes()
        .chunks(3)
        .map_while(|codon| match parse_codon(codon) {
            Codon::Protein(protein) => Some(Some(protein)),
            Codon::Stop => None,
            Codon::Invalid => Some(None),
        })
        .collect()
}
