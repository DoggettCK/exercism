pub fn series(digits: &str, len: usize) -> Vec<String> {
    if len == 0 || len > digits.len() {
        return Vec::new();
    }
    let chars: Vec<char> = digits.chars().collect();
    chars
        .windows(len)
        .map(|window| window.iter().collect())
        .collect()
}
