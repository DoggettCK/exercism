pub fn nth(n: u32) -> u32 {
    let mut count = 0;
    let mut i = 1;
    loop {
        i += 1;
        if is_prime(i) {
            if n == count {
                return i;
            }
            count += 1;
        }
    }
}

fn is_prime(n: u32) -> bool {
    n >= 2
        && (2..)
            .take_while(|i| i * i <= n)
            .all(|i| !n.is_multiple_of(i))
}
