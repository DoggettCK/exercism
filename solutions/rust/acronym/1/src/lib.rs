pub fn abbreviate(phrase: &str) -> String {
    phrase
        .split([' ', '-', '_'])
        .filter(|s| !s.is_empty())
        .flat_map(|word| split_pascal_case(word))
        .filter_map(|word| word.chars().next())
        .map(|c| c.to_ascii_uppercase())
        .collect()
}

fn split_pascal_case(s: &str) -> Vec<String> {
    let mut words = Vec::new();
    let chars: Vec<char> = s.chars().collect();
    if chars.is_empty() {
        return words;
    }

    let mut start = 0;
    for i in 1..chars.len() {
        let prev = chars[i - 1];
        let curr = chars[i];
        let next_is_lower = chars.get(i + 1).is_some_and(|c| c.is_lowercase());

        let boundary =
            curr.is_uppercase() && (prev.is_lowercase() || (prev.is_uppercase() && next_is_lower));

        if boundary {
            words.push(chars[start..i].iter().collect());
            start = i;
        }
    }

    words.push(chars[start..].iter().collect());
    words
}
