pub fn egg_count(display_value: u32) -> usize {
    let mut count: usize = 0;
    let mut remaining: u32 = display_value;
    loop {
        if remaining == 0 {
            return count;
        } else {
            count += (remaining & 1) as usize;
            remaining >>= 1;
        }
    }
}
