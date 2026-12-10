use std::collections::{HashMap, HashSet};

struct Puzzle {
    // Addends and result are stored reversed for calc/carry
    addends: Vec<Vec<char>>,
    result: Vec<char>,
    leading_letters: HashSet<char>,
    max_len: usize,
}

impl Puzzle {
    fn parse(input: &str) -> Option<Puzzle> {
        let (addends_str, result) = input.split_once(" == ").unwrap();
        let addends: Vec<&str> = addends_str.split(" + ").collect();

        let leading_letters: HashSet<char> = addends
            .iter()
            .chain(std::iter::once(&result))
            .map(|w| w.chars().next().unwrap())
            .collect();
        let letters: HashSet<char> = addends
            .iter()
            .chain(std::iter::once(&result))
            .flat_map(|w| w.chars())
            .collect();

        if letters.len() > 10 {
            return None; // More than 10 unique letters, impossible to solve
        }
        if addends.iter().any(|w| w.len() > result.len()) {
            return None; // An addend is longer than the result, impossible to solve
        }

        let addends: Vec<Vec<char>> = addends.iter().map(|w| w.chars().rev().collect()).collect();
        let result: Vec<char> = result.chars().rev().collect();
        let max_len: usize = result.len();
        Some(Puzzle {
            addends,
            result,
            leading_letters,
            max_len,
        })
    }

    fn solve_recursive(
        &self,
        column: usize,
        row: usize,
        sum: u32,
        assigned: &mut HashMap<char, u8>,
        used: &mut [bool; 10],
    ) -> bool {
        if column == self.max_len {
            return 0 == sum;
        }

        if row < self.addends.len() {
            match self.addends[row].get(column) {
                None => self.solve_recursive(column, row + 1, sum, assigned, used),
                Some(letter) => match assigned.get(letter) {
                    Some(&digit) => {
                        // Already assigned, use digit
                        self.solve_recursive(column, row + 1, sum + digit as u32, assigned, used)
                    }
                    None => {
                        // Unassigned, try candidates
                        let start: u8 = if self.leading_letters.contains(letter) {
                            1
                        } else {
                            0
                        };
                        for i in start..=9 {
                            if used[i as usize] {
                                continue;
                            }
                            assigned.insert(*letter, i);
                            used[i as usize] = true;
                            if self.solve_recursive(column, row + 1, sum + i as u32, assigned, used)
                            {
                                return true;
                            }
                            assigned.remove(letter);
                            used[i as usize] = false;
                        }

                        false
                    }
                },
            }
        } else {
            // We're on the result row, indexing is safe, and we can just
            // compare the digit equals what it should
            let digit: u8 = (sum % 10) as u8;
            let carry: u32 = sum / 10;
            let letter: char = self.result[column];

            match assigned.get(&letter) {
                None => {
                    if used[digit as usize] {
                        return false;
                    }
                    if 0 == digit && self.leading_letters.contains(&letter) {
                        return false;
                    }

                    assigned.insert(letter, digit);
                    used[digit as usize] = true;

                    if self.solve_recursive(column + 1, 0, carry, assigned, used) {
                        return true;
                    }
                    assigned.remove(&letter);
                    used[digit as usize] = false;
                    false
                }
                Some(&expected_digit) => {
                    if digit != expected_digit {
                        return false;
                    }
                    self.solve_recursive(column + 1, 0, carry, assigned, used)
                }
            }
        }
    }
}

pub fn solve(input: &str) -> Option<HashMap<char, u8>> {
    let puzzle: Puzzle = Puzzle::parse(input)?;
    let mut assigned = HashMap::new();
    let mut used = [false; 10];

    puzzle
        .solve_recursive(0, 0, 0, &mut assigned, &mut used)
        .then_some(assigned)
}
