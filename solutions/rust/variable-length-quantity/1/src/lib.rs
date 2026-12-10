#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    IncompleteNumber,
}

/// Convert a list of numbers to a stream of bytes encoded with variable length encoding.
pub fn to_bytes(values: &[u32]) -> Vec<u8> {
    values
        .iter()
        .flat_map(|&n| {
            if n == 0 {
                return vec![0];
            }

            let mut tmp = n;
            let mut bytes = Vec::new();
            let mut continuation = false;
            while tmp > 0 {
                let mut byte = (tmp & 0x7f) as u8;
                if continuation {
                    byte |= 0x80;
                }
                bytes.push(byte);
                tmp >>= 7;
                continuation = true;
            }
            bytes.reverse();
            bytes
        })
        .collect()
}

/// Given a stream of bytes, extract all numbers which are encoded in there.
pub fn from_bytes(bytes: &[u8]) -> Result<Vec<u32>, Error> {
    let mut numbers = Vec::new();
    let mut current_number: u32 = 0;
    let mut in_progress = false;

    for &byte in bytes {
        current_number = (current_number << 7) | (byte as u32 & 0x7f);
        if byte & 0x80 == 0 {
            numbers.push(current_number);
            current_number = 0;
            in_progress = false;
        } else {
            in_progress = true;
        }
    }

    if in_progress {
        return Err(Error::IncompleteNumber);
    }

    Ok(numbers)
}
