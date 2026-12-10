use std::fmt::Debug;

#[derive(Debug, PartialEq, Eq, PartialOrd, Ord)]
pub struct Tree<T: Debug + Ord> {
    label: T,
    children: Vec<Tree<T>>,
}

impl<T: Debug + Ord> Tree<T> {
    pub fn new(label: T) -> Self {
        Self {
            label,
            children: vec![],
        }
    }

    /// Builder-method for constructing a tree with children
    pub fn with_child(mut self, child: Self) -> Self {
        self.children.push(child);
        self.children.sort_by(|a, b| a.label.cmp(&b.label));
        self
    }

    pub fn pov_from(&mut self, from: &T) -> bool {
        let mut path = Vec::new();
        if !self.dfs(from, &mut path) {
            return false;
        }
        if path.is_empty() {
            return true; // Already at the root
        }
        let mut prev: Option<Tree<T>> = None;
        for i in path {
            let mut node = self.children.remove(i);
            std::mem::swap(self, &mut node);
            if let Some(p) = prev.take() {
                node.children.push(p);
                node.children.sort_by(|a, b| a.label.cmp(&b.label));
            }
            prev = Some(node);
        }
        if let Some(p) = prev {
            self.children.push(p);
            self.children.sort_by(|a, b| a.label.cmp(&b.label));
        }
        true
    }

    pub fn path_between<'a>(&'a mut self, from: &'a T, to: &'a T) -> Option<Vec<&'a T>> {
        if !self.pov_from(from) {
            return None;
        }

        let mut path = Vec::new();
        if !self.dfs(to, &mut path) {
            return None;
        }

        let mut current = &*self;
        let mut labels = vec![&current.label];
        for i in path {
            current = &current.children[i];
            labels.push(&current.label);
        }
        Some(labels)
    }

    fn dfs(&self, target: &T, path: &mut Vec<usize>) -> bool {
        if &self.label == target {
            return true;
        }
        for (i, child) in self.children.iter().enumerate() {
            path.push(i);
            if child.dfs(target, path) {
                return true;
            }
            path.pop();
        }
        false
    }
}
