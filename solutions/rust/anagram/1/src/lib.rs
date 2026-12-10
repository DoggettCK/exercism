use std::collections::HashSet;

pub fn anagrams_for<'a>(word: &str, possible_anagrams: &[&'a str]) -> HashSet<&'a str> {
    let key: String = fingerprint(word);
    let mut anagrams = vec![];

    for candidate in possible_anagrams {
        if key != fingerprint(candidate) {
            continue;
        }
        if candidate.to_lowercase() == word.to_lowercase() {
            continue;
        }

        anagrams.push(*candidate);
    }
    HashSet::from_iter(anagrams)
}

fn fingerprint(word: &str) -> String {
    let mut chars: Vec<char> = word.to_lowercase().chars().collect();
    chars.sort();
    chars.into_iter().collect()
}
