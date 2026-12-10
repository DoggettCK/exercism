use rand::Rng;
use rand::RngExt;
use std::cell::RefCell;
use std::collections::HashSet;
use std::rc::Rc;

fn generate_name<R: Rng>(rng: &mut R) -> String {
    let mut name: String = (0..2)
        .map(|_| rng.random_range(b'A'..=b'Z') as char)
        .collect();
    name.extend((0..3).map(|_| rng.random_range(b'0'..=b'9') as char));
    name
}

/// Names currently held by robots from a single factory
#[derive(Debug, Default)]
struct NameRegistry(RefCell<HashSet<String>>);

impl NameRegistry {
    fn claim<R: Rng>(&self, rng: &mut R) -> String {
        let mut names = self.0.borrow_mut();
        let mut candidate = generate_name(rng);

        while !names.insert(candidate.clone()) {
            candidate = generate_name(rng);
        }
        candidate
    }

    fn release(&self, name: &str) {
        self.0.borrow_mut().remove(name);
    }
}

/// A `RobotFactory` is responsible for ensuring that all robots produced by
/// it have a unique name. Robots from different factories can have the same
/// name.
#[derive(Debug, Default)]
pub struct RobotFactory {
    registry: Rc<NameRegistry>,
}

#[derive(Debug)]
pub struct Robot {
    name: String,
    registry: Rc<NameRegistry>,
}

impl RobotFactory {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn new_robot<R: Rng>(&mut self, rng: &mut R) -> Robot {
        Robot {
            name: self.registry.claim(rng),
            registry: Rc::clone(&self.registry),
        }
    }
}

impl Robot {
    pub fn name(&self) -> &str {
        &self.name
    }

    pub fn reset<R: Rng>(&mut self, rng: &mut R) {
        // Claim before releasing so robot can't be handed back its old name.
        let new_name = self.registry.claim(rng);
        let old_name = std::mem::replace(&mut self.name, new_name);
        self.registry.release(&old_name);
    }
}

impl Drop for Robot {
    fn drop(&mut self) {
        self.registry.release(&self.name);
    }
}
