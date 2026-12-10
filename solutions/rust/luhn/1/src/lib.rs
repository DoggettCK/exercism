/// Check a Luhn checksum.
pub fn is_valid(code: &str) -> bool {
    let reversed = code.chars().rev();
    let mut len = 0;
    let mut sum = 0;
    for c in reversed {
        if c.is_whitespace() {
            continue;
        }
        if c.is_digit(10) {
            len += 1;
            let mut val = c.to_digit(10).unwrap();
            if len % 2 == 0 {
                val *= 2;
                if val > 9 {
                    val -= 9;
                }
            }
            sum += val;
            continue;
        }
        return false;
    }

    return sum % 10 == 0 && len > 1;
}
