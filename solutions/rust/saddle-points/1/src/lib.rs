pub fn find_saddle_points(input: &[Vec<u64>]) -> Vec<(usize, usize)> {
    let mut saddle_points: Vec<(usize, usize)> = Vec::new();
    if input.is_empty() || input[0].is_empty() {
        return saddle_points;
    }

    let mut row_max: Vec<u64> = vec![];
    let mut col_min: Vec<u64> = vec![];

    row_max.resize(input.len(), 0);
    col_min.resize(input[0].len(), u64::MAX);

    for (i, row) in input.iter().enumerate() {
        for (j, &val) in row.iter().enumerate() {
            row_max[i] = row_max[i].max(val);
            col_min[j] = col_min[j].min(val);
        }
    }
    for (i, row) in input.iter().enumerate() {
        for (j, &val) in row.iter().enumerate() {
            if val == row_max[i] && val == col_min[j] {
                saddle_points.push((i, j));
            }
        }
    }

    saddle_points
}
