pub fn get_diamond(c: char) -> Vec<String> {
    let n = (c as u8 - b'A') as usize;
    let max_width = 2 * n + 1;
    let mut diamond = Vec::new();
    for ch in 'A'..=c {
        diamond.push(get_line(ch, max_width));
    }
    let bottom: Vec<String> = diamond.iter().rev().skip(1).cloned().collect();
    diamond.extend(bottom);

    diamond
}

fn get_line(c: char, max_width: usize) -> String {
    let n: usize = (c as u8 - b'A') as usize;
    let width = 2 * n + 1;
    let spaces_outer = " ".repeat((max_width - width) / 2);
    let mut line = spaces_outer.clone();

    line.push(c);
    if n > 0 {
        line.push_str(&" ".repeat(2 * n - 1));
        line.push(c);
    }
    line.push_str(&spaces_outer);
    line
}
