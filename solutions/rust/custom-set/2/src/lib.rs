use std::collections::HashMap;
use std::hash::Hash;

#[derive(Debug, PartialEq, Eq, Default)]
pub struct CustomSet<T: Eq + Hash> {
    values: HashMap<T, ()>,
}

impl<T: Eq + Hash> FromIterator<T> for CustomSet<T> {
    fn from_iter<I: IntoIterator<Item = T>>(iter: I) -> Self {
        Self {
            values: iter.into_iter().map(|v| (v, ())).collect(),
        }
    }
}

impl<T: Eq + Hash + Clone> CustomSet<T> {
    pub fn new(input: &[T]) -> Self {
        input.iter().cloned().collect()
    }

    pub fn contains(&self, element: &T) -> bool {
        self.values.contains_key(element)
    }

    pub fn add(&mut self, element: T) {
        self.values.insert(element, ());
    }

    pub fn is_subset(&self, other: &Self) -> bool {
        self.iter().all(|key| other.contains(key))
    }

    pub fn is_empty(&self) -> bool {
        self.values.is_empty()
    }

    pub fn is_disjoint(&self, other: &Self) -> bool {
        !self.iter().any(|key| other.contains(key))
    }

    #[must_use]
    pub fn intersection(&self, other: &Self) -> Self {
        self.iter()
            .filter(|key| other.contains(key))
            .cloned()
            .collect()
    }

    #[must_use]
    pub fn difference(&self, other: &Self) -> Self {
        self.iter()
            .filter(|key| !other.contains(key))
            .cloned()
            .collect()
    }

    #[must_use]
    pub fn union(&self, other: &Self) -> Self {
        self.iter().chain(other.iter()).cloned().collect()
    }

    fn iter(&self) -> impl Iterator<Item = &T> {
        self.values.keys()
    }
}
