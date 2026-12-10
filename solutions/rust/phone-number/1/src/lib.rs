pub fn number(user_number: &str) -> Option<String> {
    let digits: String = user_number.chars().filter(|c| c.is_ascii_digit()).collect();

    let cleaned = match digits.len() {
        10 => digits.as_str(),
        11 if digits.starts_with('1') => &digits[1..],
        _ => return None,
    };

    let area_code = &cleaned[0..3];
    let exchange_code = &cleaned[3..6];

    if area_code.starts_with(['0', '1']) || exchange_code.starts_with(['0', '1']) {
        return None;
    }

    Some(cleaned.to_string())
}
