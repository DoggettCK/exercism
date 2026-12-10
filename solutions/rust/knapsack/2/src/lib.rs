#[derive(Debug)]
pub struct Item {
    pub weight: u32,
    pub value: u32,
}

pub fn maximum_value(max_weight: u32, items: &[Item]) -> u32 {
    let capacity = max_weight as usize;
    let mut table = vec![vec![0; capacity + 1]; items.len() + 1];

    for (i, item) in items.iter().enumerate() {
        let weight = item.weight as usize;
        for w in 0..=capacity {
            let skip = table[i][w];
            table[i + 1][w] = skip;
            if weight <= w {
                table[i + 1][w] = skip.max(table[i][w - weight] + item.value);
            }
        }
    }
    table[items.len()][capacity]
}
