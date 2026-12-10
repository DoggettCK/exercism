use std::collections::HashSet;

pub fn sum_of_multiples(limit: u32, factors: &[u32]) -> u32 {
    let mut set: HashSet<u32> = HashSet::new();

    for &factor in factors {
        let mut current = factor;
        while current < limit {
            set.insert(current);
            current += factor;
        }
    }

    set.iter().sum()
}
