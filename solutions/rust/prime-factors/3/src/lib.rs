pub fn factors(n: u64) -> Vec<u64> {
    let mut factors: Vec<u64> = vec![];

    let mut candidate: u64 = 2;
    let mut remaining = n;
    while remaining > 1 {
        while remaining.is_multiple_of(candidate) {
            remaining /= candidate;
            factors.push(candidate);
        }

        if candidate * candidate > remaining {
            if remaining > 1 {
                factors.push(remaining);
            }
            break;
        }

        candidate += 1;
    }
    factors
}
