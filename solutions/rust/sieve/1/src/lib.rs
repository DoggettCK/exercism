pub fn primes_up_to(upper_bound: u64) -> Vec<u64> {
    let mut candidates = vec![true; upper_bound as usize + 1];

    for i in 2..=(upper_bound) {
        for j in (i * i..=upper_bound).step_by(i as usize) {
            candidates[j as usize] = false;
        }
    }

    (2..=upper_bound)
        .filter(|&i| candidates[i as usize])
        .collect()
}
