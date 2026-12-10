pub fn answer(command: &str) -> Option<i32> {
    let rest = command.strip_prefix("What is ")?.strip_suffix("?")?;
    let tokens: Vec<&str> = rest.split_whitespace().collect();
    let [first, tail @ ..] = tokens.as_slice() else {
        return None;
    };
    eval(num(first)?, tail)
}

fn eval(acc: i32, tokens: &[&str]) -> Option<i32> {
    let (acc, tail) = match tokens {
        [] => return Some(acc),
        ["plus", n, tail @ ..] => (acc.checked_add(num(n)?)?, tail),
        ["minus", n, tail @ ..] => (acc.checked_sub(num(n)?)?, tail),
        ["multiplied", "by", n, tail @ ..] => (acc.checked_mul(num(n)?)?, tail),
        ["divided", "by", n, tail @ ..] => (acc.checked_div(num(n)?)?, tail),
        ["raised", "to", "the", n, "power", tail @ ..] => (acc.checked_pow(ordinal(n)?)?, tail),
        _ => return None,
    };
    eval(acc, tail)
}

fn num(s: &str) -> Option<i32> {
    s.parse().ok()
}

fn ordinal(s: &str) -> Option<u32> {
    s.trim_end_matches(|c: char| c.is_ascii_alphabetic())
        .parse()
        .ok()
}
