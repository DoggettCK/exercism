pub struct Luhn {
    code: String,
}

impl Luhn {
    pub fn is_valid(&self) -> bool {
        let mut len = 0;
        let mut sum = 0;
        for c in self.code.chars().rev().filter(|c| !c.is_whitespace()) {
            let Some(mut val) = c.to_digit(10) else {
                return false;
            };

            len += 1;
            if len % 2 == 0 {
                val *= 2;
                if val > 9 {
                    val -= 9;
                }
            }
            sum += val;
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
