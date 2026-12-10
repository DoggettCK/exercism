pub fn answer(command: &str) -> Option<i32> {
    let rest = command.strip_prefix("What is ")?.strip_suffix("?")?;
    let tokens: Vec<&str> = rest.split_whitespace().collect();
    let [first, tail @ ..] = tokens.as_slice() else {
        return None;
    };
    let acc = first.parse::<i32>().ok()?;
    eval(acc, tail)
}

fn eval(acc: i32, tokens: &[&str]) -> Option<i32> {
    match tokens {
        [] => Some(acc),
        ["plus", n, tail @ ..] => eval(acc + n.parse::<i32>().ok()?, tail),
        ["minus", n, tail @ ..] => eval(acc - n.parse::<i32>().ok()?, tail),
        ["multiplied", "by", n, tail @ ..] => eval(acc * n.parse::<i32>().ok()?, tail),
        ["divided", "by", n, tail @ ..] => eval(acc / n.parse::<i32>().ok()?, tail),
        _ => None,
    }
}
