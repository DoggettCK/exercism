const LETTER_SCORES: [u64; 26] = [
    1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10,
];

/// Compute the Scrabble score for a word.
pub fn score(word: &str) -> u64 {
    word.chars()
        .filter_map(|c| {
            let idx = (c.to_ascii_uppercase() as usize).checked_sub('A' as usize)?;
            LETTER_SCORES.get(idx).copied()
        })
        .sum()
}
