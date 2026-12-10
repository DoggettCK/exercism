use std::collections::HashMap;
use std::hash::Hash;

#[derive(Debug, PartialEq, Eq, Default)]
pub struct CustomSet<T: Eq + Hash> {
    values: HashMap<T, ()>,
}

impl<T: Eq + Hash + Clone> CustomSet<T> {
    pub fn new(input: &[T]) -> Self {
        Self {
            values: input.iter().cloned().map(|v| (v, ())).collect(),
        }
    }

    pub fn contains(&self, element: &T) -> bool {
        self.values.contains_key(element)
    }

    pub fn add(&mut self, element: T) {
        self.values.insert(element, ());
    }

    pub fn is_subset(&self, other: &Self) -> bool {
        for key in self.values.keys() {
            if !other.values.contains_key(key) {
                return false;
            }
        }
        true
    }

    pub fn is_empty(&self) -> bool {
        self.values.is_empty()
    }

    pub fn is_disjoint(&self, other: &Self) -> bool {
        for key in self.values.keys() {
            if other.values.contains_key(key) {
                return false;
            }
        }
        true
    }

    #[must_use]
    pub fn intersection(&self, other: &Self) -> Self {
        let mut values = HashMap::new();

        for key in self.values.keys() {
            if other.values.contains_key(key) {
                values.insert(key.clone(), ());
            }
        }
        for key in other.values.keys() {
            if self.values.contains_key(key) {
                values.insert(key.clone(), ());
            }
        }

        Self { values }
    }

    #[must_use]
    pub fn difference(&self, other: &Self) -> Self {
        let mut values = self.values.clone();

        for key in other.values.keys() {
            values.remove(key);
        }

        Self { values }
    }

    #[must_use]
    pub fn union(&self, other: &Self) -> Self {
        let mut values = self.values.clone();

        for key in other.values.keys() {
            values.insert(key.clone(), ());
        }

        Self { values }
    }
}
