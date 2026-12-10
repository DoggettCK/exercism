pub fn primes_up_to(upper_bound: u64) -> Vec<u64> {
    let n = upper_bound as usize;
    let mut candidates = vec![true; n + 1];

    for i in (2..).take_while(|&i| i * i <= n) {
        if candidates[i] {
            for j in (i * i..=n).step_by(i) {
                candidates[j] = false;
            }
        }
    }

    candidates
        .iter()
        .enumerate()
        .skip(2)
        .filter(|&(_, &p)| p)
        .map(|(i, _)| i as u64)
        .collect()
}
