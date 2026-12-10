use std::collections::HashMap;

pub fn count(nucleotide: char, dna: &str) -> Result<usize, char> {
    if !is_char_valid(nucleotide) {
        return Err(nucleotide);
    }
    Ok(nucleotide_counts(dna)?[&nucleotide])
}

pub fn nucleotide_counts(dna: &str) -> Result<HashMap<char, usize>, char> {
    let mut map: HashMap<char, usize> = HashMap::from([('A', 0), ('C', 0), ('G', 0), ('T', 0)]);

    for c in dna.chars() {
        *map.get_mut(&c).ok_or(c)? += 1;
    }

    Ok(map)
}

fn is_char_valid(nucleotide: char) -> bool {
    matches!(nucleotide, 'A' | 'C' | 'G' | 'T')
}
