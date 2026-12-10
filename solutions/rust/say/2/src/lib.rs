const ONES: [&str; 20] = [
    "zero",
    "one",
    "two",
    "three",
    "four",
    "five",
    "six",
    "seven",
    "eight",
    "nine",
    "ten",
    "eleven",
    "twelve",
    "thirteen",
    "fourteen",
    "fifteen",
    "sixteen",
    "seventeen",
    "eighteen",
    "nineteen",
];

const TENS: [&str; 10] = [
    "zero", "ten", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety",
];

const SUFFIXES: [&str; 7] = [
    "",
    "thousand",
    "million",
    "billion",
    "trillion",
    "quadrillion",
    "quintillion",
];

pub fn encode(n: u64) -> String {
    if n == 0 {
        return "zero".to_string();
    }

    let mut chunks = Vec::new();
    let mut tmp = n;
    while tmp > 0 {
        chunks.push((tmp % 1000) as usize);
        tmp /= 1000;
    }

    chunks
        .into_iter()
        .zip(SUFFIXES)
        .rev()
        .filter(|&(chunk, _)| chunk != 0)
        .map(|(chunk, suffix)| {
            let words = say_chunk(chunk);
            if suffix.is_empty() {
                words
            } else {
                format!("{words} {suffix}")
            }
        })
        .collect::<Vec<String>>()
        .join(" ")
}

fn say_chunk(n: usize) -> String {
    let (hundreds, rest) = (n / 100, n % 100);
    match (hundreds, rest) {
        (0, _) => say_under_100(rest),
        (_, 0) => format!("{} hundred", ONES[hundreds]),
        _ => format!("{} hundred {}", ONES[hundreds], say_under_100(rest)),
    }
}

fn say_under_100(n: usize) -> String {
    let (tens, ones) = (n / 10, n % 10);
    match (tens, ones) {
        (0 | 1, _) => ONES[n].to_string(),
        (_, 0) => TENS[tens].to_string(),
        _ => format!("{}-{}", TENS[tens], ONES[ones]),
    }
}
