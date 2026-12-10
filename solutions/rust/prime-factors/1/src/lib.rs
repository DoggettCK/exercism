pub fn factors(n: u64) -> Vec<u64> {
    let mut primes: Vec<u64> = vec![];

    let mut candidate = 2;
    let mut _n = n;
    loop {
        if _n <= 1 {
            break;
        }
        loop {
            if _n % candidate != 0 {
                break;
            }
            _n /= candidate;
            primes.push(candidate);
        }

        candidate += 1;
    }
    return primes;
}
