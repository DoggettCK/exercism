pub struct Matrix {
    data: Vec<Vec<u32>>,
    rows: usize,
    cols: usize,
}

impl Matrix {
    pub fn new(input: &str) -> Self {
        let data: Vec<Vec<u32>> = input
            .lines()
            .map(|line| {
                line.split_whitespace()
                    .map(|num| num.parse::<u32>().unwrap())
                    .collect()
            })
            .collect();
        let rows = data.len();
        let cols = data[0].len();

        Self { data, rows, cols }
    }

    pub fn row(&self, row_no: usize) -> Option<Vec<u32>> {
        if row_no == 0 || row_no > self.rows {
            return None;
        }

        Some(self.data[row_no - 1].clone())
    }

    pub fn column(&self, col_no: usize) -> Option<Vec<u32>> {
        if col_no == 0 || col_no > self.cols {
            return None;
        }

        Some(self.data.iter().map(|row| row[col_no - 1]).collect())
    }
}
