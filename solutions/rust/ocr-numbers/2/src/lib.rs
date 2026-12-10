#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    InvalidRowCount(usize),
    InvalidColumnCount(usize),
}

pub fn convert(input: &str) -> Result<String, Error> {
    let lines: Vec<&str> = input.lines().collect();
    let row_count = lines.len();
    if !row_count.is_multiple_of(4) {
        return Err(Error::InvalidRowCount(row_count));
    }

    lines
        .chunks(4)
        .map(|band| {
            let width = band[0].len();
            if let Some(bad) = band
                .iter()
                .find(|l| !l.len().is_multiple_of(3) || l.len() != width)
            {
                return Err(Error::InvalidColumnCount(bad.len()));
            }
            Ok((0..width)
                .step_by(3)
                .map(|col| recognize_digit(band, col).unwrap_or('?'))
                .collect())
        })
        .collect::<Result<Vec<String>, Error>>()
        .map(|bands| bands.join(","))
}

fn recognize_digit(band: &[&str], col: usize) -> Option<char> {
    let glyph = [
        &band[0][col..col + 3],
        &band[1][col..col + 3],
        &band[2][col..col + 3],
        &band[3][col..col + 3],
    ];
    match glyph {
        [" _ ", "| |", "|_|", "   "] => Some('0'),
        ["   ", "  |", "  |", "   "] => Some('1'),
        [" _ ", " _|", "|_ ", "   "] => Some('2'),
        [" _ ", " _|", " _|", "   "] => Some('3'),
        ["   ", "|_|", "  |", "   "] => Some('4'),
        [" _ ", "|_ ", " _|", "   "] => Some('5'),
        [" _ ", "|_ ", "|_|", "   "] => Some('6'),
        [" _ ", "  |", "  |", "   "] => Some('7'),
        [" _ ", "|_|", "|_|", "   "] => Some('8'),
        [" _ ", "|_|", " _|", "   "] => Some('9'),
        _ => None,
    }
}
