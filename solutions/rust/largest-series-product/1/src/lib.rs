#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    SpanTooLong,
    InvalidDigit(char),
}

pub fn lsp(string_digits: &str, span: usize) -> Result<u64, Error> {
    if span == 0 {
        return Ok(1);
    }

    // I would've used standard sliding-window pattern, but keeping a rolling
    // product is more complicated than just multiplying the new digit and
    // dividing by the old one, since we have to handle zeros, so can't use that
    // trick, and have to find the product of each span.
    string_digits
        .chars()
        .map(|c| c.to_digit(10).map(u64::from).ok_or(Error::InvalidDigit(c)))
        .collect::<Result<Vec<u64>, Error>>()?
        .windows(span)
        .map(|w| w.iter().product())
        .max()
        .ok_or(Error::SpanTooLong)
}
