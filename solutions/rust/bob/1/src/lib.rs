pub fn reply(message: &str) -> &str {
    let trimmed = message.trim();
    let is_uppercase = trimmed == trimmed.to_uppercase();
    let is_question = trimmed.ends_with("?");
    let contains_letters = trimmed.chars().any(|c| c.is_alphabetic());

    if trimmed.is_empty() {
        "Fine. Be that way!"
    } else if contains_letters && is_uppercase {
        if is_question {
            "Calm down, I know what I'm doing!"
        } else {
            "Whoa, chill out!"
        }
    } else if is_question {
        "Sure."
    } else {
        "Whatever."
    }
}
