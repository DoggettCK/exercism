/// Determines whether the supplied string is a valid ISBN number
pub fn is_valid_isbn(isbn: &str) -> bool {
    let digits: Option<Vec<u32>> = isbn
        .chars()
        .rev()
        .filter(|&c| c != '-')
        .enumerate()
        .map(|(i, c)| match c {
            'X' if i == 0 => Some(10),
            _ => c.to_digit(10),
        })
        .collect();

    match digits {
        Some(d) if d.len() == 10 => d
            .iter()
            .zip(1..)
            .map(|(value, i)| value * i)
            .sum::<u32>()
            .is_multiple_of(11),
        _ => false,
    }
}
