use std::collections::HashSet;

pub fn check(candidate: &str) -> bool {
    let mut chars: HashSet<char> = HashSet::new();

    for c in candidate.to_lowercase().chars() {
        if chars.contains(&c) {
            return false;
        }
        if c.is_alphabetic() {
            chars.insert(c);
        }
    }
    true
}
