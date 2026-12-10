pub fn square(s: u32) -> u64 {
    u64::pow(2, s - 1)
}

pub fn total() -> u64 {
    (1..65).fold(0, |acc, x| acc + square(x))
}
