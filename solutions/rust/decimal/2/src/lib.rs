use std::cmp::Ordering;
use std::ops::{Add, Mul, Sub};

use num_bigint::BigInt;

#[derive(PartialEq, Eq, Debug)]
/// Type implementing arbitrary precision decimal arithmetic.
///
/// Always stored in normalized form (no trailing zeroes after the decimal
/// point), so equal values have identical fields and derived `PartialEq` is
/// correct.
pub struct Decimal {
    // coefficient, sign included: -12.34 -> -1234
    digits: BigInt,
    // digits after the decimal point: -12.34 -> 2
    scale: u32,
}

impl Decimal {
    pub fn try_from(input: &str) -> Option<Self> {
        let (int_part, frac_part) = input.split_once('.').unwrap_or((input, ""));
        let scale = u32::try_from(frac_part.len()).ok()?;
        let digits = BigInt::parse_bytes(format!("{int_part}{frac_part}").as_bytes(), 10)?;

        Some(Decimal::new(digits, scale))
    }

    /// Builds a normalized `Decimal` by stripping trailing fractional zeroes.
    fn new(mut digits: BigInt, mut scale: u32) -> Self {
        while scale > 0 && &digits % 10 == BigInt::from(0) {
            digits /= 10;
            scale -= 1;
        }

        Self { digits, scale }
    }

    fn aligned(&self, other: &Self) -> (BigInt, BigInt, u32) {
        let scale = self.scale.max(other.scale);
        let a = &self.digits * BigInt::from(10u32).pow(scale - self.scale);
        let b = &other.digits * BigInt::from(10u32).pow(scale - other.scale);
        (a, b, scale)
    }
}

impl Ord for Decimal {
    fn cmp(&self, other: &Self) -> Ordering {
        let (a, b, _) = self.aligned(other);
        a.cmp(&b)
    }
}

impl PartialOrd for Decimal {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
        Some(self.cmp(other))
    }
}

impl Add for Decimal {
    type Output = Self;

    fn add(self, other: Self) -> Self {
        let (a, b, scale) = self.aligned(&other);
        Self::new(a + b, scale)
    }
}

impl Sub for Decimal {
    type Output = Self;

    fn sub(self, other: Self) -> Self {
        let (a, b, scale) = self.aligned(&other);
        Self::new(a - b, scale)
    }
}

impl Mul for Decimal {
    type Output = Self;

    fn mul(self, other: Self) -> Self {
        Self::new(self.digits * other.digits, self.scale + other.scale)
    }
}
