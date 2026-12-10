pub struct PascalsTriangle {
    rows: Vec<Vec<u32>>,
}

impl PascalsTriangle {
    pub fn new(row_count: u32) -> Self {
        let mut rows: Vec<Vec<u32>> = vec![];
        for i in 0..row_count {
            let mut row = vec![1; (i + 1) as usize];
            for j in 1..i {
                row[j as usize] =
                    rows[(i - 1) as usize][(j - 1) as usize] + rows[(i - 1) as usize][j as usize];
            }
            rows.push(row);
        }
        Self { rows }
    }

    pub fn rows(&self) -> Vec<Vec<u32>> {
        self.rows.to_vec()
    }
}
