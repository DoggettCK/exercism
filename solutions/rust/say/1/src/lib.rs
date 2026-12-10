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
        chunks.push((tmp % 1000) as u16);
        tmp /= 1000;
    }

    chunks
        .iter()
        .enumerate()
        .rev()
        .filter_map(|(i, &chunk)| {
            if chunk == 0 {
                None
            } else {
                match i {
                    0 => Some(hundreds_to_words(chunk)),
                    _ => Some(format!("{} {}", hundreds_to_words(chunk), SUFFIXES[i])),
                }
            }
        })
        .collect::<Vec<String>>()
        .join(" ")
}

fn hundreds_to_words(n: u16) -> String {
    let mut words = Vec::new();
    if n >= 100 {
        words.push(format!("{} hundred", ONES[(n / 100) as usize]));
    }
    let remainder = n % 100;
    if remainder >= 20 {
        let tens = TENS[(remainder / 10) as usize];
        match remainder % 10 {
            0 => words.push(tens.to_string()),
            ones => {
                words.push(format!("{}-{}", tens, ONES[ones as usize]));
            }
        }
    } else if remainder > 0 {
        words.push(ONES[remainder as usize].to_string());
    }
    words.join(" ")
}
