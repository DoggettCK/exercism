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
    if n < 2 {
        return false;
    }
    let mut i = 2;
    while i * i <= n {
        if n % i == 0 {
            return false;
        }
        i += 1;
    }
    true
}
