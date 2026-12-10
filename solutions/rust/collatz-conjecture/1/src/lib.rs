pub fn collatz(n: u64) -> Option<u64> {
    let mut steps = 0;
    let mut current = n;
    loop {
        if current == 1 {
            return Some(steps);
        } else if current == 0 {
            return None;
        } else if current % 2 == 0 {
            current /= 2;
        } else {
            current = current * 3 + 1;
        }
        steps += 1;
    }
}
