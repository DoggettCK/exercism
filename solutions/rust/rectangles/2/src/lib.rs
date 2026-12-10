use std::collections::HashMap;

enum Cell {
    Corner,
    Horizontal,
    Vertical,
}

type Grid = HashMap<(usize, usize), Cell>;

pub fn count(lines: &[&str]) -> u32 {
    let mut grid = Grid::new();
    let mut corners = Vec::new();

    for (r, line) in lines.iter().enumerate() {
        for (c, ch) in line.chars().enumerate() {
            let cell = match ch {
                '+' => {
                    corners.push((r, c));
                    Cell::Corner
                }
                '-' => Cell::Horizontal,
                '|' => Cell::Vertical,
                _ => continue,
            };
            grid.insert((r, c), cell);
        }
    }

    let mut count = 0;

    for (i, &(top, left)) in corners.iter().enumerate() {
        for &(bottom, right) in &corners[i + 1..] {
            // Corners are row-major, so this pair is a top-left/bottom-right
            // diagonal. The other two corners are implicitly checked: only a
            // '+' passes both a horizontal and vertical edge check.
            if bottom > top
                && right > left
                && horizontal(&grid, top, left, right)
                && horizontal(&grid, bottom, left, right)
                && vertical(&grid, left, top, bottom)
                && vertical(&grid, right, top, bottom)
            {
                count += 1;
            }
        }
    }

    count
}

fn horizontal(grid: &Grid, row: usize, left: usize, right: usize) -> bool {
    (left..=right).all(|c| matches!(grid.get(&(row, c)), Some(Cell::Corner | Cell::Horizontal)))
}

fn vertical(grid: &Grid, col: usize, top: usize, bottom: usize) -> bool {
    (top..=bottom).all(|r| matches!(grid.get(&(r, col)), Some(Cell::Corner | Cell::Vertical)))
}
