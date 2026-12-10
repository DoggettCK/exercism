const CONTINUATION_BIT: u8 = 0x80;
const DATA_BITS: u8 = 7;
const DATA_MASK: u8 = 0x7f;

#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    IncompleteNumber,
}

/// Convert a list of numbers to a stream of bytes encoded with variable length encoding.
pub fn to_bytes(values: &[u32]) -> Vec<u8> {
    values.iter().copied().flat_map(encode).collect()
}

fn encode(mut n: u32) -> Vec<u8> {
    let mut bytes = vec![(n as u8 & DATA_MASK)];
    n >>= DATA_BITS;
    while n > 0 {
        bytes.push(n as u8 & DATA_MASK | CONTINUATION_BIT);
        n >>= DATA_BITS;
    }
    bytes.reverse();
    bytes
}

/// Given a stream of bytes, extract all numbers which are encoded in there.
pub fn from_bytes(bytes: &[u8]) -> Result<Vec<u32>, Error> {
    if bytes.last().is_some_and(|&b| b & CONTINUATION_BIT != 0) {
        return Err(Error::IncompleteNumber);
    }

    let mut numbers = Vec::new();
    let mut current: u32 = 0;
    for &byte in bytes {
        current = (current << DATA_BITS) | u32::from(byte & DATA_MASK);
        if byte & CONTINUATION_BIT == 0 {
            numbers.push(current);
            current = 0;
        }
    }

    Ok(numbers)
}
