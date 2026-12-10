use std::collections::HashMap;

enum Type {
    Corner,
    Horizontal,
    Vertical,
}

pub fn count(lines: &[&str]) -> u32 {
    let mut grid: HashMap<(usize, usize), Type> = HashMap::new();
    let mut corners: Vec<(usize, usize)> = Vec::new();

    for (r, line) in lines.iter().enumerate() {
        for (c, ch) in line.chars().enumerate() {
            match ch {
                '+' => {
                    grid.insert((r, c), Type::Corner);
                    corners.push((r, c));
                }
                '-' => {
                    grid.insert((r, c), Type::Horizontal);
                }
                '|' => {
                    grid.insert((r, c), Type::Vertical);
                }
                _ => {}
            }
        }
    }

    let mut count: u32 = 0;

    for i in 0..corners.len() {
        for j in i + 1..corners.len() {
            let (r1, c1) = corners[i];
            let (r2, c2) = corners[j];

            if r1 == r2 || c2 <= c1 {
                continue; // Skip if they are on the same row or column
            }

            // Check if the edges are valid
            if is_valid_edge(&grid, r1, c1, r1, c2)
                && is_valid_edge(&grid, r1, c2, r2, c2)
                && is_valid_edge(&grid, r2, c2, r2, c1)
                && is_valid_edge(&grid, r2, c1, r1, c1)
            {
                count += 1;
            }
        }
    }

    count
}

fn is_valid_edge(
    grid: &HashMap<(usize, usize), Type>,
    r1: usize,
    c1: usize,
    r2: usize,
    c2: usize,
) -> bool {
    if r1 == r2 {
        // Horizontal edge
        for c in c1.min(c2)..=c1.max(c2) {
            if !matches!(
                grid.get(&(r1, c)),
                Some(Type::Horizontal) | Some(Type::Corner)
            ) {
                return false;
            }
        }
    } else if c1 == c2 {
        // Vertical edge
        for r in r1.min(r2)..=r1.max(r2) {
            if !matches!(
                grid.get(&(r, c1)),
                Some(Type::Vertical) | Some(Type::Corner)
            ) {
                return false;
            }
        }
    } else {
        return false; // Not a straight edge
    }
    true
}
