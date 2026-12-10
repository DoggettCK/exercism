fn gcd(a: u8, b: u8) -> u8 {
    if b == 0 { a } else { gcd(b, a % b) }
}

#[derive(PartialEq, Eq, Debug)]
pub enum Bucket {
    One,
    Two,
}

/// A struct to hold your results in.
#[derive(PartialEq, Eq, Debug)]
pub struct BucketStats {
    /// The total number of "moves" it should take to reach the desired number of liters, including
    /// the first fill.
    pub moves: u8,
    /// Which bucket should end up with the desired number of liters? (Either "one" or "two")
    pub goal_bucket: Bucket,
    /// How many liters are left in the other bucket?
    pub other_bucket: u8,
}

/// Solve the bucket problem
pub fn solve(
    capacity_1: u8,
    capacity_2: u8,
    goal: u8,
    start_bucket: &Bucket,
) -> Option<BucketStats> {
    if goal > capacity_1 && goal > capacity_2 {
        return None;
    }

    let gcd = gcd(capacity_1, capacity_2);

    if !goal.is_multiple_of(gcd) {
        return None;
    }

    let (start_cap, other_cap) = match start_bucket {
        Bucket::One => (capacity_1, capacity_2),
        Bucket::Two => (capacity_2, capacity_1),
    };
    let mut start = start_cap;
    let mut other = 0;
    let mut steps = 1;

    if other_cap == goal {
        return Some(BucketStats {
            moves: 2,
            goal_bucket: match start_bucket {
                Bucket::One => Bucket::Two,
                Bucket::Two => Bucket::One,
            },
            other_bucket: start_cap,
        });
    }

    loop {
        if start == goal || other == goal {
            break;
        }

        let transfer = start.min(other_cap - other);
        start -= transfer;
        other += transfer;
        steps += 1;

        if start == goal || other == goal {
            break;
        }

        if start == 0 {
            start = start_cap;
            steps += 1;
        } else if other == other_cap {
            other = 0;
            steps += 1;
        }
    }

    match start_bucket {
        Bucket::One if start == goal => Some(BucketStats {
            moves: steps,
            goal_bucket: Bucket::One,
            other_bucket: other,
        }),
        Bucket::One if other == goal => Some(BucketStats {
            moves: steps,
            goal_bucket: Bucket::Two,
            other_bucket: start,
        }),
        Bucket::Two if start == goal => Some(BucketStats {
            moves: steps,
            goal_bucket: Bucket::Two,
            other_bucket: other,
        }),
        Bucket::Two if other == goal => Some(BucketStats {
            moves: steps,
            goal_bucket: Bucket::One,
            other_bucket: start,
        }),
        _ => None,
    }
}
