pub fn rotate(input: &str, key: u8) -> String {
    input
        .chars()
        .map(|c| match c {
            'a'..='z' => shift(c, b'a', key),
            'A'..='Z' => shift(c, b'A', key),
            _ => c,
        })
        .collect()
}

fn shift(c: char, base: u8, key: u8) -> char {
    (base + (c as u8 - base + key % 26) % 26) as char
}
