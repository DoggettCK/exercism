pub fn encrypt(input: &str) -> String {
    let mut stripped = input
        .to_ascii_lowercase()
        .chars()
        .filter(|c| c.is_ascii_alphanumeric())
        .collect::<String>();

    if stripped.is_empty() {
        return stripped;
    }
    let len = stripped.len();
    let cols = (1..).find(|c| c * c >= len).unwrap();
    let rows = if cols * (cols - 1) >= len {
        cols - 1
    } else {
        cols
    };
    let needed_spaces = cols * rows - len;
    stripped.push_str(&" ".repeat(needed_spaces));

    transpose(&stripped, rows, cols)
}

fn transpose(s: &str, rows: usize, cols: usize) -> String {
    let mut out = String::with_capacity(rows * cols + cols);
    for col in 0..cols {
        if col > 0 {
            out.push(' ');
        }
        for row in 0..rows {
            let i = row * cols + col;
            out.push_str(&s[i..i + 1]);
        }
    }
    out
}
