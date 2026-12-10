pub fn encode(source: &str) -> String {
    let mut output = String::new();
    let mut chars = source.chars().peekable();

    while let Some(c) = chars.next() {
        let mut count = 1;
        while chars.next_if_eq(&c).is_some() {
            count += 1;
        }
        if count > 1 {
            output.push_str(&count.to_string());
        }
        output.push(c);
    }

    output
}

pub fn decode(source: &str) -> String {
    let mut output = String::new();
    let mut count = 0;

    for c in source.chars() {
        if let Some(digit) = c.to_digit(10) {
            count = count * 10 + digit;
        } else {
            output.extend(std::iter::repeat_n(c, count.max(1) as usize));
            count = 0;
        }
    }
    output
}
