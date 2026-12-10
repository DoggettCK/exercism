pub fn recite(start_bottles: u32, take_down: u32) -> String {
    (start_bottles - (take_down - 1)..=start_bottles)
        .rev()
        .map(verse)
        .collect::<Vec<_>>()
        .join("\n\n")
}

fn verse(n: u32) -> String {
    let number_words = [
        "No", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
    ];
    let n = n as usize;
    let number_word = number_words[n];
    let next_number_word = number_words[n - 1].to_lowercase();
    let plural = if n == 1 { "" } else { "s" };
    let next_plural = if n == 2 { "" } else { "s" };
    [
        format!("{number_word} green bottle{plural} hanging on the wall,"),
        format!("{number_word} green bottle{plural} hanging on the wall,"),
        "And if one green bottle should accidentally fall,".to_string(),
        format!("There'll be {next_number_word} green bottle{next_plural} hanging on the wall."),
    ]
    .join("\n")
}
