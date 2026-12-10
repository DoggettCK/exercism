use std::collections::{HashMap, HashSet};

#[derive(Default)]
struct State {
    assigned: HashMap<char, u8>,
    used: [bool; 10],
}

impl State {
    fn assign(&mut self, letter: char, digit: u8) {
        self.assigned.insert(letter, digit);
        self.used[digit as usize] = true;
    }

    fn unassign(&mut self, letter: char) {
        if let Some(digit) = self.assigned.remove(&letter) {
            self.used[digit as usize] = false;
        }
    }

    fn digit_for(&self, letter: char) -> Option<u8> {
        self.assigned.get(&letter).copied()
    }

    fn is_used(&self, digit: u8) -> bool {
        self.used[digit as usize]
    }
}

struct Puzzle {
    // Addends and result are stored reversed for calc/carry
    addends: Vec<Vec<char>>,
    result: Vec<char>,
    leading_letters: HashSet<char>,
}

impl Puzzle {
    fn parse(input: &str) -> Option<Puzzle> {
        let (addends_str, result) = input.split_once(" == ")?;
        let addends: Vec<&str> = addends_str.split(" + ").collect();

        let words: Vec<&str> = addends
            .iter()
            .copied()
            .chain(std::iter::once(result))
            .collect();
        let leading_letters: HashSet<char> =
            words.iter().map(|w| w.chars().next().unwrap()).collect();
        let letters: HashSet<char> = words.iter().flat_map(|w| w.chars()).collect();

        if letters.len() > 10 {
            return None; // More than 10 unique letters, impossible to solve
        }
        if addends.iter().any(|w| w.len() > result.len()) {
            return None; // An addend is longer than the result, impossible to solve
        }

        let addends: Vec<Vec<char>> = addends.iter().map(|w| w.chars().rev().collect()).collect();
        let result: Vec<char> = result.chars().rev().collect();
        Some(Puzzle {
            addends,
            result,
            leading_letters,
        })
    }

    fn solve_recursive(&self, column: usize, row: usize, sum: u32, state: &mut State) -> bool {
        if column == self.result.len() {
            sum == 0
        } else if row < self.addends.len() {
            self.solve_addend(column, row, sum, state)
        } else {
            self.solve_result(column, sum, state)
        }
    }

    fn solve_addend(&self, column: usize, row: usize, sum: u32, state: &mut State) -> bool {
        match self.addends[row].get(column) {
            None => self.solve_recursive(column, row + 1, sum, state),
            Some(&letter) => {
                if let Some(assigned) = state.digit_for(letter) {
                    // Already assigned, use digit
                    self.solve_recursive(column, row + 1, sum + u32::from(assigned), state)
                } else {
                    // Unassigned, try candidates
                    let start = if self.leading_letters.contains(&letter) {
                        1
                    } else {
                        0
                    };
                    for digit in start..=9 {
                        if state.is_used(digit) {
                            continue;
                        }
                        state.assign(letter, digit);
                        if self.solve_recursive(column, row + 1, sum + u32::from(digit), state) {
                            return true;
                        }
                        state.unassign(letter);
                    }

                    false
                }
            }
        }
    }

    fn solve_result(&self, column: usize, sum: u32, state: &mut State) -> bool {
        // We're on the result row, indexing is safe, and we can just
        // compare the assigned digit equals what it should
        let expected = (sum % 10) as u8;
        let carry: u32 = sum / 10;
        let letter = self.result[column];

        if let Some(assigned) = state.digit_for(letter) {
            expected == assigned && self.solve_recursive(column + 1, 0, carry, state)
        } else if state.is_used(expected)
            || (expected == 0 && self.leading_letters.contains(&letter))
        {
            false
        } else {
            state.assign(letter, expected);

            if self.solve_recursive(column + 1, 0, carry, state) {
                true
            } else {
                state.unassign(letter);
                false
            }
        }
    }
}

pub fn solve(input: &str) -> Option<HashMap<char, u8>> {
    let puzzle = Puzzle::parse(input)?;
    let mut state = State::default();

    puzzle
        .solve_recursive(0, 0, 0, &mut state)
        .then_some(state.assigned)
}
