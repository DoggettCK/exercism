pub struct Luhn {
    code: String,
}

impl Luhn {
    pub fn is_valid(&self) -> bool {
        self.code
            .chars()
            .rev()
            .filter(|c| !c.is_whitespace())
            .try_fold((0, 0), |(len, sum), c| {
                let mut d = c.to_digit(10)?;
                if len % 2 == 1 {
                    let doubled = d * 2;
                    if doubled > 9 {
                        d = doubled - 9;
                    } else {
                        d = doubled;
                    };
                }
                Some((len + 1, sum + d))
            })
            .is_some_and(|(len, sum)| sum % 10 == 0 && len > 1)
    }
}

impl<T: ToString> From<T> for Luhn {
    fn from(input: T) -> Self {
        Self {
            code: input.to_string(),
        }
    }
}
