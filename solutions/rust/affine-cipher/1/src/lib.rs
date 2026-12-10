/// While the problem description indicates a return status of 1 should be returned on errors,
/// it is much more common to return a `Result`, so we provide an error type for the result here.
#[derive(Debug, Eq, PartialEq)]
pub enum AffineCipherError {
    NotCoprime(i32),
}

/// Encodes the plaintext using the affine cipher with key (`a`, `b`). Note that, rather than
/// returning a return code, the more common convention in Rust is to return a `Result`.
pub fn encode(plaintext: &str, a: i32, b: i32) -> Result<String, AffineCipherError> {
    if !is_coprime(a, 26) {
        return Err(AffineCipherError::NotCoprime(a));
    }
    let chars: Vec<char> = plaintext
        .chars()
        .filter_map(|c| {
            if c.is_ascii_alphabetic() {
                let i = (c.to_ascii_lowercase() as u8 - b'a') as i32;
                let encoded = (a * i + b).rem_euclid(26);
                Some((encoded as u8 + b'a') as char)
            } else if c.is_ascii_digit() {
                Some(c)
            } else {
                None
            }
        })
        .collect();

    let result = chars
        .chunks(5)
        .map(|chunk| chunk.iter().collect::<String>())
        .collect::<Vec<String>>()
        .join(" ");

    Ok(result)
}

/// Decodes the ciphertext using the affine cipher with key (`a`, `b`). Note that, rather than
/// returning a return code, the more common convention in Rust is to return a `Result`.
pub fn decode(ciphertext: &str, a: i32, b: i32) -> Result<String, AffineCipherError> {
    if !is_coprime(a, 26) {
        return Err(AffineCipherError::NotCoprime(a));
    }
    let a_inv = (1..26).find(|&x| (a * x) % 26 == 1).unwrap();
    let result = ciphertext
        .chars()
        .filter_map(|c| {
            if c.is_ascii_alphabetic() {
                let i = (c.to_ascii_lowercase() as u8 - b'a') as i32;
                let decoded = (a_inv * (i - b)).rem_euclid(26);
                Some((decoded as u8 + b'a') as char)
            } else if c.is_ascii_digit() {
                Some(c)
            } else {
                None
            }
        })
        .collect::<String>();

    Ok(result)
}

fn gcd(mut a: i32, mut b: i32) -> i32 {
    while b != 0 {
        (a, b) = (b, a % b);
    }
    a.abs()
}

fn is_coprime(a: i32, b: i32) -> bool {
    gcd(a, b) == 1
}
