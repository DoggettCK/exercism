use std::{cell::RefCell, collections::HashSet, rc::Rc};

use rand::{Rng, RngExt};

fn generate_name<R: Rng>(rng: &mut R) -> String {
    let letters: String = (0..2)
        .map(|_| rng.random_range(b'A'..=b'Z') as char)
        .collect();
    let digits: String = (0..3)
        .map(|_| rng.random_range(b'0'..=b'9') as char)
        .collect();
    format!("{}{}", letters, digits)
}

/// A `RobotFactory` is responsible for ensuring that all robots produced by
/// it have a unique name. Robots from different factories can have the same
/// name.
#[derive(Debug, Default)]
pub struct RobotFactory {
    names: Rc<RefCell<HashSet<String>>>,
}

#[derive(Debug, Default)]
pub struct Robot {
    name: String,
    names: Rc<RefCell<HashSet<String>>>,
}

impl RobotFactory {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn new_robot<R: Rng>(&mut self, rng: &mut R) -> Robot {
        let mut robot = Robot {
            name: String::new(),
            names: Rc::clone(&self.names),
        };

        robot.assign_unique_name(rng);
        robot
    }
}

impl Robot {
    pub fn name(&self) -> &str {
        &self.name
    }

    pub fn reset<R: Rng>(&mut self, rng: &mut R) {
        let old = std::mem::take(&mut self.name);
        self.assign_unique_name(rng);
        // Release old only after picking a new one to avoid a race condition
        // where the same name is picked again.
        self.names.borrow_mut().remove(&old);
    }

    fn assign_unique_name<R: Rng>(&mut self, rng: &mut R) {
        let mut names = self.names.borrow_mut();
        loop {
            let candidate = generate_name(rng);
            if names.insert(candidate.clone()) {
                self.name = candidate;
                break;
            }
        }
    }
}

impl Drop for Robot {
    // Return name to pool on destructor
    fn drop(&mut self) {
        self.names.borrow_mut().remove(&self.name);
    }
}
