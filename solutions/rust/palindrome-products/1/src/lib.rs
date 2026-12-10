use std::collections::HashSet;

#[derive(Debug, Clone, PartialEq, Eq)]
pub struct Palindrome {
    factors: HashSet<(u64, u64)>,
    value: u64,
}

impl Palindrome {
    pub fn value(&self) -> u64 {
        self.value
    }

    pub fn into_factors(self) -> HashSet<(u64, u64)> {
        self.factors
    }
}

pub fn palindrome_products(min: u64, max: u64) -> Option<(Palindrome, Palindrome)> {
    let mut smallest: Option<Palindrome> = None;
    let mut largest: Option<Palindrome> = None;

    for i in min..=max {
        for j in i..=max {
            let product = i * j;
            if is_palindrome(product) {
                record(&mut smallest, product, (i, j), |a, b| a < b);
                record(&mut largest, product, (i, j), |a, b| a > b);
            }
        }
    }
    smallest.zip(largest)
}

fn is_palindrome(n: u64) -> bool {
    let mut rev: u64 = 0;
    let mut temp: u64 = n;
    while temp != 0 {
        rev = rev * 10 + temp % 10;
        temp /= 10;
    }
    rev == n
}

fn record(
    slot: &mut Option<Palindrome>,
    product: u64,
    factors: (u64, u64),
    is_better: fn(u64, u64) -> bool,
) {
    match slot {
        Some(p) if p.value == product => {
            p.factors.insert(factors);
        }
        Some(p) if !is_better(product, p.value) => {}
        _ => {
            *slot = Some(Palindrome {
                factors: HashSet::from([factors]),
                value: product,
            });
        }
    }
}
