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
        self.add_child(child);
        self
    }

    pub fn pov_from(&mut self, from: &T) -> bool {
        let Some(path) = self.path_to(from) else {
            return false;
        };

        for i in path {
            let mut node = self.children.remove(i);
            std::mem::swap(self, &mut node);
            node.sort_children();
            self.children.push(node);
        }
        self.sort_children();
        true
    }

    /// Reroots the tree so that the path from `from` to `to` is preserved, and
    /// returns the labels along that path.
    pub fn path_between<'a>(&'a mut self, from: &'a T, to: &'a T) -> Option<Vec<&'a T>> {
        if !self.pov_from(from) {
            return None;
        }

        let path = self.path_to(to)?;
        let mut current = &*self;
        let mut labels = vec![&current.label];

        for i in path {
            current = &current.children[i];
            labels.push(&current.label);
        }
        Some(labels)
    }

    fn path_to(&self, target: &T) -> Option<Vec<usize>> {
        let mut path = Vec::new();
        self.dfs(target, &mut path).then_some(path)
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

    fn add_child(&mut self, child: Self) {
        self.children.push(child);
        self.sort_children();
    }

    fn sort_children(&mut self) {
        self.children.sort();
    }
}
