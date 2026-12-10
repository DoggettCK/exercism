pub struct RailFence {
    rails: usize,
}

impl RailFence {
    pub fn new(rails: usize) -> RailFence {
        RailFence { rails }
    }

    pub fn encode(&self, text: &str) -> String {
        let mut rows = vec![String::new(); self.rails];

        for (row, c) in self.rail_pattern().zip(text.chars()) {
            rows[row].push(c);
        }

        rows.concat()
    }

    pub fn decode(&self, cipher: &str) -> String {
        let n = cipher.chars().count();

        let mut row_lengths = vec![0; self.rails];
        for row in self.rail_pattern().take(n) {
            row_lengths[row] += 1;
        }

        let mut chars = cipher.chars();
        let mut rows: Vec<Vec<char>> = row_lengths
            .iter()
            .map(|&len| chars.by_ref().take(len).collect())
            .collect();

        self.rail_pattern()
            .take(n)
            .map(|row| rows[row].remove(0))
            .collect()
    }

    fn rail_pattern(&self) -> impl Iterator<Item = usize> {
        (0..self.rails).chain((1..self.rails - 1).rev()).cycle()
    }
}
