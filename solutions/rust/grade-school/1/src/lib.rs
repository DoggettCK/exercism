use std::collections::{HashMap, HashSet};

#[derive(Default)]
pub struct School {
    roster: HashMap<u32, Vec<String>>,
    enrolled: HashSet<String>,
}

impl School {
    pub fn new() -> School {
        School::default()
    }

    pub fn add(&mut self, grade: u32, student: &str) {
        if self.enrolled.insert(student.to_string()) {
            if let Some(v) = self.roster.get_mut(&grade) {
                v.push(student.to_string());
            } else {
                self.roster.insert(grade, vec![student.to_string()]);
            }
        }
    }

    pub fn grades(&self) -> Vec<u32> {
        let mut grades: Vec<u32> = self.roster.keys().copied().collect();
        grades.sort_unstable();
        grades
    }

    // If `grade` returned a reference, `School` would be forced to keep a `Vec<String>`
    // internally to lend out. By returning an owned vector of owned `String`s instead,
    // the internal structure can be completely arbitrary. The tradeoff is that some data
    // must be copied each time `grade` is called.
    pub fn grade(&self, grade: u32) -> Vec<String> {
        if let Some(v) = self.roster.get(&grade) {
            let mut students: Vec<String> = v.iter().cloned().collect();
            students.sort_unstable();
            students
        } else {
            vec![]
        }
    }
}
