pub fn spiral_matrix(size: u32) -> Vec<Vec<u32>> {
    let mut output: Vec<Vec<u32>> = vec![vec![0; size as usize]; size as usize];
    let (mut r, mut c, mut dr, mut dc) = (0i32, 0i32, 0i32, 1i32);
    for v in 1..=size * size {
        output[r as usize][c as usize] = v;
        let (nr, nc) = (r + dr, c + dc);
        if nr < 0
            || nr >= size as i32
            || nc < 0
            || nc >= size as i32
            || output[nr as usize][nc as usize] != 0
        {
            (dr, dc) = (dc, -dr);
        }
        r += dr;
        c += dc;
    }
    output
}
