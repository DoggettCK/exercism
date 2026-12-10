pub fn annotate(garden: &[&str]) -> Vec<String> {
    let n = garden.len();

    if 0 == n {
        return vec![];
    }
    let m = garden[0].len();

    if 0 == m {
        return vec!["".to_string(); n];
    }

    annotate_garden(garden, n, m)
}

fn annotate_garden(garden: &[&str], n: usize, m: usize) -> Vec<String> {
    let mut result = vec![String::new(); n];

    for i in 0..n {
        for j in 0..m {
            if garden[i].as_bytes()[j] == b'*' {
                result[i].push('*');
            } else {
                let mut count = 0;
                let neighbors = neighbors(i, j, n, m);
                for (ni, nj) in neighbors {
                    if garden[ni].as_bytes()[nj] == b'*' {
                        count += 1;
                    }
                }
                if count > 0 {
                    result[i].push((count as u8 + b'0') as char);
                } else {
                    result[i].push(' ');
                }
            }
        }
    }

    result
}

fn neighbors(i: usize, j: usize, n: usize, m: usize) -> Vec<(usize, usize)> {
    let (i, j, n, m) = (i as isize, j as isize, n as isize, m as isize);
    let candidates = [
        (i - 1, j - 1),
        (i - 1, j),
        (i - 1, j + 1),
        (i, j - 1),
        (i, j + 1),
        (i + 1, j - 1),
        (i + 1, j),
        (i + 1, j + 1),
    ];
    candidates
        .iter()
        .filter(|(x, y)| *x >= 0 && *x < n && *y >= 0 && *y < m)
        .map(|(x, y)| (*x as usize, *y as usize))
        .collect()
}
