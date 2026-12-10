pub fn translate(input: &str) -> String {
    input
        .split_ascii_whitespace()
        .map(|word| {
            let (consonants, rest) = word.split_at(split_index(word));
            format!("{}{}ay", rest, consonants)
        })
        .collect::<Vec<String>>()
        .join(" ")
}

fn split_index(word: &str) -> usize {
    let bytes = word.as_bytes();
    let mut i = 0;
    loop {
        match &bytes[i..] {
            // hit vowel or end, split here
            [] | [b'a' | b'e' | b'i' | b'o' | b'u', ..] => return i,
            // "xr"/"yt" at start count as vowels
            [b'x', b'r', ..] | [b'y', b't', ..] if i == 0 => return 0,
            // "qu" goes with any preceding consonants
            [b'q', b'u', ..] => i += 2,
            // "y" after one or more consonants acts as vowel
            [b'y', ..] if i > 0 => return i,
            // keep going on consonants
            [_, ..] => i += 1,
        }
    }
}
