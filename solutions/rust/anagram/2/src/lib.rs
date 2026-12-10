use std::collections::HashSet;

pub fn anagrams_for<'a>(word: &str, possible_anagrams: &[&'a str]) -> HashSet<&'a str> {
    let key = fingerprint(word);
    let word_lower = word.to_lowercase();
    possible_anagrams
        .iter()
        .filter(|c| fingerprint(c) == key && c.to_lowercase() != word_lower)
        .copied()
        .collect()
}

fn fingerprint(word: &str) -> String {
    let mut chars: Vec<char> = word.to_lowercase().chars().collect();
    chars.sort();
    chars.into_iter().collect()
}
