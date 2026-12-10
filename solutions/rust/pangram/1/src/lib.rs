use std::collections::HashSet;

/// Determine whether a sentence is a pangram.
pub fn is_pangram(sentence: &str) -> bool {
    let expected_letters: HashSet<char> = "abcdefghijklmnopqrstuvwxyz".chars().collect();
    let letters: HashSet<char> = sentence
        .to_lowercase()
        .chars()
        .filter(|c| c.is_ascii_alphabetic())
        .collect();

    expected_letters.is_subset(&letters)
}
