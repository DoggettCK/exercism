use std::collections::HashSet;
use std::collections::VecDeque;

#[derive(PartialEq, Eq, Debug, Clone, Copy)]
pub enum Bucket {
    One,
    Two,
}

impl Bucket {
    fn other(&self) -> Bucket {
        match self {
            Bucket::One => Bucket::Two,
            Bucket::Two => Bucket::One,
        }
    }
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
    let (start_cap, other_cap) = match start_bucket {
        Bucket::One => (capacity_1, capacity_2),
        Bucket::Two => (capacity_2, capacity_1),
    };
    let forbidden = (0, other_cap);

    let first = (start_cap, 0);
    let mut visited = HashSet::from([first]);
    let mut queue = VecDeque::from([(first, 1)]);

    while let Some(((start, other), moves)) = queue.pop_front() {
        if start == goal {
            return Some(BucketStats {
                moves,
                goal_bucket: *start_bucket,
                other_bucket: other,
            });
        }
        if other == goal {
            return Some(BucketStats {
                moves,
                goal_bucket: start_bucket.other(),
                other_bucket: start,
            });
        }

        let to_other = start.min(other_cap - other);
        let to_start = other.min(start_cap - start);

        let next_states = [
            (start_cap, other),                   // Fill start bucket
            (start, other_cap),                   // Fill other bucket
            (0, other),                           // Empty start bucket
            (start, 0),                           // Empty other bucket
            (start - to_other, other + to_other), // Pour from start to other
            (start + to_start, other - to_start), // Pour from other to start
        ];

        for next in next_states {
            if next != forbidden && visited.insert(next) {
                queue.push_back((next, moves + 1));
            }
        }
    }

    None
}
