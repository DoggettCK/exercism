pub struct Matrix {
    data: Vec<Vec<u32>>,
}

impl Matrix {
    pub fn new(input: &str) -> Self {
        let data = input
            .lines()
            .map(|line| {
                line.split_whitespace()
                    .map(|num| num.parse::<u32>().unwrap())
                    .collect()
            })
            .collect();
        Self { data }
    }

    pub fn row(&self, row_no: usize) -> Option<Vec<u32>> {
        self.data.get(row_no.checked_sub(1)?).cloned()
    }

    pub fn column(&self, col_no: usize) -> Option<Vec<u32>> {
        let idx = col_no.checked_sub(1)?;
        let mut rows: Vec<_> = self.data.iter().map(|r| r.iter()).collect();

        std::iter::from_fn(|| rows.iter_mut().map(|it| it.next().copied()).collect()).nth(idx)
    }
}
