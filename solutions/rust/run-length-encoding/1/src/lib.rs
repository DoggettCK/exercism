pub fn encode(source: &str) -> String {
    let mut chunks: Vec<String> = vec![];

    let mut count = 0;
    let mut current_char: Option<char> = None;

    for c in source.chars() {
        if current_char.is_none() {
            current_char = Some(c);
            count = 1;
        } else if current_char.unwrap() == c {
            count += 1;
        } else {
            if count > 1 {
                chunks.push(format!("{}{}", count, current_char.unwrap()));
            } else {
                chunks.push(current_char.unwrap().to_string());
            }
            current_char = Some(c);
            count = 1;
        }
    }

    if let Some(c) = current_char {
        if count > 1 {
            chunks.push(format!("{}{}", count, c));
        } else {
            chunks.push(c.to_string());
        }
    }

    chunks.join("")
}

pub fn decode(source: &str) -> String {
    let mut count = 0;
    let mut output: Vec<String> = vec![];

    for c in source.chars() {
        if c.is_ascii_digit() {
            count = count * 10 + c.to_digit(10).unwrap();
        } else {
            if count == 0 {
                output.push(c.to_string());
            } else {
                output.push(c.to_string().repeat(count as usize));
            }
            count = 0;
        }
    }
    output.join("")
}
