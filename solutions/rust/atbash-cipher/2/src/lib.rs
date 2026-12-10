const A: u8 = b'a';
const Z: u8 = b'z';

/// "Encipher" with the Atbash cipher.
pub fn encode(plain: &str) -> String {
    let chars: Vec<char> = plain
        .to_ascii_lowercase()
        .chars()
        .filter_map(transform)
        .collect();

    chars
        .chunks(5)
        .map(|chunk| chunk.iter().collect::<String>())
        .collect::<Vec<String>>()
        .join(" ")
}

/// "Decipher" with the Atbash cipher.
pub fn decode(cipher: &str) -> String {
    cipher
        .to_ascii_lowercase()
        .chars()
        .filter_map(transform)
        .collect()
}

fn transform(c: char) -> Option<char> {
    if c.is_ascii_alphabetic() {
        Some((Z - (c as u8 - A)) as char)
    } else if c.is_ascii_digit() {
        Some(c)
    } else {
        None
    }
}
