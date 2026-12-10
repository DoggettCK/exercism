use rand::RngExt;

const RANDOM_KEY_LENGTH: usize = 256;

#[derive(Clone, Copy)]
enum Offset {
    Decrypt = -1,
    Encrypt = 1,
}

pub fn encode(key: &str, s: &str) -> Option<String> {
    if !validate_key(key) {
        return None;
    }

    Some(shift(key, s, Offset::Encrypt))
}

pub fn decode(key: &str, s: &str) -> Option<String> {
    if !validate_key(key) {
        return None;
    }

    Some(shift(key, s, Offset::Decrypt))
}

pub fn encode_random(s: &str) -> (String, String) {
    let key = random_key();
    let encoded = encode(&key, s).unwrap();
    (key, encoded)
}

fn validate_key(key: &str) -> bool {
    !key.is_empty() && key.chars().all(|c| c.is_ascii_lowercase())
}

fn random_key() -> String {
    let mut rng = rand::rng();
    (0..RANDOM_KEY_LENGTH)
        .map(|_| rng.random_range(b'a'..=b'z') as char)
        .collect()
}

fn shift(key: &str, s: &str, offset_dir: Offset) -> String {
    let dir = offset_dir as i8;
    s.bytes()
        .zip(key.bytes().cycle())
        .map(|(c, k)| {
            let offset = dir * (k - b'a') as i8;
            (((c - b'a') as i8 + offset).rem_euclid(26) as u8 + b'a') as char
        })
        .collect()
}
