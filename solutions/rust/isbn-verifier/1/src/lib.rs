/// Determines whether the supplied string is a valid ISBN number
pub fn is_valid_isbn(isbn: &str) -> bool {
    let mut checksum: u32 = 0;
    let mut count = 0;
    for (i, c) in isbn.chars().rev().filter(|&c| c != '-').enumerate() {
        let Some(value) = (match c {
            'X' => Some(10),
            _ => c.to_digit(10),
        }) else {
            return false;
        };

        if value == 10 && i != 0 {
            return false;
        }
        count += 1;
        checksum += (i as u32 + 1) * value;
    }
    count == 10 && checksum % 11 == 0
}
