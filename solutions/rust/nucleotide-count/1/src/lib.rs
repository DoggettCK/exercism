use std::collections::HashMap;

pub fn count(nucleotide: char, dna: &str) -> Result<usize, char> {
    if !is_char_valid(nucleotide) {
        return Err(nucleotide);
    }
    let mut count: usize = 0;

    for c in dna.chars() {
        if !is_char_valid(c) {
            return Err(c);
        }
        if c == nucleotide {
            count += 1;
        }
    }
    Ok(count)
}

pub fn nucleotide_counts(dna: &str) -> Result<HashMap<char, usize>, char> {
    let mut map: HashMap<char, usize> = HashMap::new();
    map.insert('A', 0);
    map.insert('C', 0);
    map.insert('G', 0);
    map.insert('T', 0);

    for c in dna.chars() {
        if !is_char_valid(c) {
            return Err(c);
        }
        *map.entry(c).or_insert(0) += 1;
    }
    Ok(map)
}

fn is_char_valid(nucleotide: char) -> bool {
    match nucleotide {
        'G' => true,
        'T' => true,
        'C' => true,
        'A' => true,
        _ => false,
    }
}
