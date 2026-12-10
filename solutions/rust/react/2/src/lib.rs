use std::collections::HashMap;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct InputCellId(usize); // index into `inputs`
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct ComputeCellId(usize); // index into `computes`
#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]
pub struct CallbackId(usize);

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum CellId {
    Input(InputCellId),
    Compute(ComputeCellId),
}

#[derive(Debug, PartialEq, Eq)]
pub enum RemoveCallbackError {
    NonexistentCell,
    NonexistentCallback,
}

type ComputeFunc<'a, T> = Box<dyn Fn(&[T]) -> T + 'a>;
type CallbackFunc<'a, T> = Box<dyn FnMut(T) + 'a>;

struct ComputeCell<'a, T> {
    deps: Vec<CellId>,
    func: ComputeFunc<'a, T>,
    value: T,
    callbacks: HashMap<CallbackId, CallbackFunc<'a, T>>,
}

pub struct Reactor<'a, T> {
    inputs: Vec<T>,
    computes: Vec<ComputeCell<'a, T>>,
    next_callback_id: usize,
}

impl<'a, T: Copy + PartialEq> Reactor<'a, T> {
    pub fn new() -> Self {
        Self {
            inputs: Vec::new(),
            computes: Vec::new(),
            next_callback_id: 0,
        }
    }

    /// Creates an input cell with the specified initial value, returning its ID.
    pub fn create_input(&mut self, initial: T) -> InputCellId {
        let id = InputCellId(self.inputs.len());
        self.inputs.push(initial);
        id
    }

    /// Creates a compute cell with the specified dependencies and compute function.
    /// The compute function is expected to take in its arguments in the same order as specified in
    /// `dependencies`.
    ///
    /// If any dependency doesn't exist, returns an Err with that nonexistent dependency.
    pub fn create_compute<F: Fn(&[T]) -> T + 'a>(
        &mut self,
        dependencies: &[CellId],
        compute_func: F,
    ) -> Result<ComputeCellId, CellId> {
        let values = self.dep_values(dependencies)?;
        let value = compute_func(&values);

        self.computes.push(ComputeCell {
            deps: dependencies.to_vec(),
            func: Box::new(compute_func),
            value,
            callbacks: HashMap::new(),
        });

        Ok(ComputeCellId(self.computes.len() - 1))
    }

    /// Retrieves the current value of the cell, or None if the cell does not exist.
    pub fn value(&self, id: CellId) -> Option<T> {
        match id {
            CellId::Input(input_id) => self.inputs.get(input_id.0).copied(),
            CellId::Compute(compute_id) => self.computes.get(compute_id.0).map(|c| c.value),
        }
    }

    /// Sets the value of the specified input cell.
    ///
    /// Returns false if the cell does not exist.
    pub fn set_value(&mut self, id: InputCellId, new_value: T) -> bool {
        let Some(cell) = self.inputs.get_mut(id.0) else {
            return false;
        };

        let old_values: Vec<T> = self.computes.iter().map(|c| c.value).collect();

        *cell = new_value;

        for i in 0..self.computes.len() {
            let values = self
                .dep_values(&self.computes[i].deps)
                .expect("dependencies are validated on creation and cells are never removed");

            self.computes[i].value = (self.computes[i].func)(&values);
        }

        for (cell, old) in self.computes.iter_mut().zip(old_values) {
            if cell.value != old {
                for callback in cell.callbacks.values_mut() {
                    callback(cell.value);
                }
            }
        }
        true
    }

    /// Adds a callback to the specified compute cell.
    ///
    /// Returns the ID of the just-added callback, or None if the cell doesn't exist.
    pub fn add_callback<F: FnMut(T) + 'a>(
        &mut self,
        id: ComputeCellId,
        callback: F,
    ) -> Option<CallbackId> {
        let cell = self.computes.get_mut(id.0)?;

        let callback_id = CallbackId(self.next_callback_id);
        self.next_callback_id += 1;

        cell.callbacks.insert(callback_id, Box::new(callback));
        Some(callback_id)
    }

    /// Removes the specified callback, using an ID returned from add_callback.
    ///
    /// Returns an Err if either the cell or callback does not exist.
    pub fn remove_callback(
        &mut self,
        cell_id: ComputeCellId,
        callback: CallbackId,
    ) -> Result<(), RemoveCallbackError> {
        let cell = self
            .computes
            .get_mut(cell_id.0)
            .ok_or(RemoveCallbackError::NonexistentCell)?;

        cell.callbacks
            .remove(&callback)
            .map(|_| ())
            .ok_or(RemoveCallbackError::NonexistentCallback)
    }

    fn dep_values(&self, deps: &[CellId]) -> Result<Vec<T>, CellId> {
        deps.iter().map(|&dep| self.value(dep).ok_or(dep)).collect()
    }
}
