pub struct Luhn {
    code: String,
}

impl Luhn {
    pub fn is_valid(&self) -> bool {
        let reversed = self.code.chars().rev();
        let mut len = 0;
        let mut sum = 0;
        for c in reversed {
            if c.is_whitespace() {
                continue;
            }
            if c.is_ascii_digit() {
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

        sum % 10 == 0 && len > 1
    }
}

impl<T: ToString> From<T> for Luhn {
    fn from(input: T) -> Self {
        Self {
            code: input.to_string(),
        }
    }
}
