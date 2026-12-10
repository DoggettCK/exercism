use std::collections::HashMap;

const GROUP_COSTS: [u32; 6] = [0, 800, 1520, 2160, 2560, 3000];
const FIVE_THREE_SAVINGS: u32 = GROUP_COSTS[5] + GROUP_COSTS[3] - 2 * GROUP_COSTS[4];

pub fn lowest_price(books: &[u32]) -> u32 {
    let mut counts: HashMap<u32, u32> = HashMap::new();

    for &book in books {
        *counts.entry(book).or_insert(0) += 1;
    }

    let mut groups_of = [0u32; 6];
    while !counts.is_empty() {
        groups_of[counts.len()] += 1;
        for count in counts.values_mut() {
            *count -= 1;
        }
        counts.retain(|_, count| *count > 0);
    }

    let swaps = groups_of[5].min(groups_of[3]);
    let total: u32 = groups_of
        .iter()
        .zip(GROUP_COSTS.iter())
        .map(|(n, cost)| n * cost)
        .sum();

    total - swaps * FIVE_THREE_SAVINGS
}
