// The code below is a stub. Just enough to satisfy the compiler.
// In order to pass the tests you can add-to or change any of this code.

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
    let mut bands: Vec<String> = vec![];

    for chunk in lines.chunks(4) {
        let mut numbers = String::new();
        let width = chunk[0].len();
        if !width.is_multiple_of(3) || chunk.iter().any(|line| line.len() != width) {
            return Err(Error::InvalidColumnCount(width));
        }
        (0..width)
            .step_by(3)
            .for_each(|i| match recognize_digit(chunk, i) {
                Some(digit) => numbers.push(digit),
                None => numbers.push('?'),
            });
        bands.push(numbers);
    }

    Ok(bands.join(","))
}

fn recognize_digit(chunk: &[&str], index: usize) -> Option<char> {
    let digit = &[
        &chunk[0][index..index + 3],
        &chunk[1][index..index + 3],
        &chunk[2][index..index + 3],
    ];
    match digit {
        [" _ ", "| |", "|_|"] => Some('0'),
        ["   ", "  |", "  |"] => Some('1'),
        [" _ ", " _|", "|_ "] => Some('2'),
        [" _ ", " _|", " _|"] => Some('3'),
        ["   ", "|_|", "  |"] => Some('4'),
        [" _ ", "|_ ", " _|"] => Some('5'),
        [" _ ", "|_ ", "|_|"] => Some('6'),
        [" _ ", "  |", "  |"] => Some('7'),
        [" _ ", "|_|", "|_|"] => Some('8'),
        [" _ ", "|_|", " _|"] => Some('9'),
        _ => None,
    }
}
