pub struct RailFence {
    rails: usize,
    cycle: usize,
}

impl RailFence {
    pub fn new(rails: usize) -> RailFence {
        RailFence {
            rails,
            cycle: 2 * (rails - 1),
        }
    }

    pub fn encode(&self, text: &str) -> String {
        let mut rows = vec![String::new(); self.rails];

        for (i, c) in text.chars().enumerate() {
            rows[self.get_row(i)].push(c);
        }

        rows.concat()
    }

    pub fn decode(&self, cipher: &str) -> String {
        let chars: Vec<char> = cipher.chars().collect();
        let mut row_lengths = vec![0; self.rails];

        for i in 0..chars.len() {
            row_lengths[self.get_row(i)] += 1;
        }

        let mut rows: Vec<Vec<char>> = Vec::with_capacity(self.rails);
        let mut start = 0;
        for &length in &row_lengths {
            rows.push(chars[start..start + length].to_vec());
            start += length;
        }

        (0..cipher.len())
            .map(|i| rows[self.get_row(i)].remove(0))
            .collect()
    }

    fn get_row(&self, col: usize) -> usize {
        if self.rails == 1 {
            return 0;
        }
        let p = col % self.cycle;
        if p < self.rails { p } else { self.cycle - p }
    }
}
