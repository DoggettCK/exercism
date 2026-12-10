use std::collections::HashMap;
use std::thread;

pub fn frequency(input: &[&str], worker_count: usize) -> HashMap<char, usize> {
    let chunk_size = input.len().div_ceil(worker_count).max(1);

    thread::scope(|s| {
        let handles: Vec<_> = input
            .chunks(chunk_size)
            .map(|chunk| {
                s.spawn(move || {
                    let mut local: HashMap<char, usize> = HashMap::new();
                    for c in chunk
                        .iter()
                        .flat_map(|line| line.chars())
                        .filter(|c| c.is_alphabetic())
                        .flat_map(char::to_lowercase)
                    {
                        *local.entry(c).or_insert(0) += 1;
                    }
                    local
                })
            })
            .collect();

        let mut total = HashMap::new();
        for h in handles {
            for (c, n) in h.join().unwrap() {
                *total.entry(c).or_insert(0) += n;
            }
        }

        total
    })
}
