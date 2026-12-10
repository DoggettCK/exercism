use std::collections::HashSet;

pub fn find(sum: u32) -> HashSet<[u32; 3]> {
    let mut solutions = HashSet::new();

    for a in 1..sum {
        for b in a + 1..(sum - a) {
            let c = sum - a - b;
            if a * a + b * b == c * c {
                solutions.insert([a, b, c]);
            }
        }
    }
    solutions
}
