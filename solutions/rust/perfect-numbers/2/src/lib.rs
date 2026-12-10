#[derive(Debug, PartialEq, Eq)]
pub enum Classification {
    Abundant,
    Perfect,
    Deficient,
}

pub fn classify(num: u64) -> Option<Classification> {
    if num == 0 {
        return None;
    }

    match aliquot_sum(num).cmp(&num) {
        std::cmp::Ordering::Less => Some(Classification::Deficient),
        std::cmp::Ordering::Equal => Some(Classification::Perfect),
        std::cmp::Ordering::Greater => Some(Classification::Abundant),
    }
}

fn aliquot_sum(n: u64) -> u64 {
    if n == 1 {
        return 0;
    }
    let mut sum = 1;
    let mut d = 2;
    while d * d <= n {
        if n.is_multiple_of(d) {
            sum += d;
            let pair = n / d;
            if pair != d {
                sum += pair;
            }
        }
        d += 1;
    }
    sum
}
