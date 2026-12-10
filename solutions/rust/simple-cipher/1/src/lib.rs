use rand::RngExt;

const RANDOM_KEY_LENGTH: usize = 256;

pub fn encode(key: &str, s: &str) -> Option<String> {
    if !validate_key(key) {
        return None;
    }
    let encoded: String = s
        .bytes()
        .zip(key.bytes().cycle())
        .map(|(c, k)| {
            let offset = (k - b'a') as i8;
            (((c - b'a') as i8 + offset).rem_euclid(26) as u8 + b'a') as char
        })
        .collect();

    Some(encoded)
}

pub fn decode(key: &str, s: &str) -> Option<String> {
    if !validate_key(key) {
        return None;
    }

    let decoded: String = s
        .bytes()
        .zip(key.bytes().cycle())
        .map(|(c, k)| {
            let offset = -1 * (k - b'a') as i8;
            (((c - b'a') as i8 + offset).rem_euclid(26) as u8 + b'a') as char
        })
        .collect();

    Some(decoded)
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
