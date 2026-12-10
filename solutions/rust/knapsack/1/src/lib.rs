#[derive(Debug)]
pub struct Item {
    pub weight: u32,
    pub value: u32,
}

pub fn maximum_value(max_weight: u32, items: &[Item]) -> u32 {
    let mut table: Vec<Vec<u32>> = vec![vec![0; (max_weight + 1) as usize]; items.len() + 1];
    for i in 1..=items.len() {
        let item = &items[i - 1];
        for w in 0..=max_weight {
            if item.weight > w {
                table[i][w as usize] = table[i - 1][w as usize];
            } else {
                table[i][w as usize] = std::cmp::max(
                    table[i - 1][w as usize],
                    table[i - 1][(w - item.weight) as usize] + item.value,
                );
            }
        }
    }
    table[items.len()][max_weight as usize]
}
