use std::collections::HashMap;

const GROUP_COSTS: [u32; 6] = [0, 800, 1520, 2160, 2560, 3000];

pub fn lowest_price(books: &[u32]) -> u32 {
    let mut counts = HashMap::new();

    for &book in books {
        *counts.entry(book).or_insert(0) += 1;
    }
    let mut groups = Vec::<usize>::new();
    while !counts.is_empty() {
        let mut group_size = 0;
        for book in counts.keys().cloned().collect::<Vec<_>>() {
            if let Some(count) = counts.get_mut(&book) {
                *count -= 1;
                group_size += 1;
                if *count == 0 {
                    counts.remove(&book);
                }
            }
        }
        groups.push(group_size);
    }

    let fives = groups.iter().filter(|&&g| g == 5).count() as u32;
    let threes = groups.iter().filter(|&&g| g == 3).count() as u32;
    let swaps = std::cmp::min(fives, threes) as u32;

    let mut total_cost = 0u32;

    for group_size in groups {
        total_cost += GROUP_COSTS[group_size];
    }

    total_cost - swaps * (GROUP_COSTS[5] + GROUP_COSTS[3] - 2 * GROUP_COSTS[4])
}
