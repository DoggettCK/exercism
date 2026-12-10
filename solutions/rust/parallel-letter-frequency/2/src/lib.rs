use std::collections::HashMap;
use std::thread;

pub fn frequency(input: &[&str], worker_count: usize) -> HashMap<char, usize> {
    let chunk_size = input.len().div_ceil(worker_count.max(1)).max(1);

    thread::scope(|s| {
        let handles: Vec<_> = input
            .chunks(chunk_size)
            .map(|chunk| s.spawn(move || count(chunk)))
            .collect();

        let mut total = HashMap::new();
        for h in handles {
            for (c, n) in h.join().expect("worker thread panicked") {
                *total.entry(c).or_insert(0) += n;
            }
        }

        total
    })
}

fn count(lines: &[&str]) -> HashMap<char, usize> {
    let mut counts = HashMap::new();
    for c in lines
        .iter()
        .flat_map(|line| line.chars())
        .filter(|c| c.is_alphabetic())
        .flat_map(char::to_lowercase)
    {
        *counts.entry(c).or_insert(0) += 1;
    }
    counts
}
