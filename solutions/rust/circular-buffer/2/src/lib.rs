pub struct CircularBuffer<T> {
    values: Vec<Option<T>>,
    read_index: usize,
    write_index: usize,
}

#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    EmptyBuffer,
    FullBuffer,
}

impl<T> CircularBuffer<T> {
    pub fn new(capacity: usize) -> Self {
        Self {
            values: (0..capacity).map(|_| None).collect(),
            read_index: 0,
            write_index: 0,
        }
    }

    pub fn write(&mut self, element: T) -> Result<(), Error> {
        if self.is_full() {
            return Err(Error::FullBuffer);
        }

        self.values[self.write_index] = Some(element);
        self.write_index = self.advance(self.write_index);
        Ok(())
    }

    pub fn read(&mut self) -> Result<T, Error> {
        let element = self.values[self.read_index]
            .take()
            .ok_or(Error::EmptyBuffer)?;

        self.read_index = self.advance(self.read_index);
        Ok(element)
    }

    pub fn clear(&mut self) {
        while self.read().is_ok() {}
    }

    pub fn overwrite(&mut self, element: T) {
        if self.is_full() {
            let _ = self.read(); // Discard the oldest element
        }

        let _ = self.write(element); // Write the new element
    }

    fn is_full(&self) -> bool {
        self.values[self.write_index].is_some()
    }

    fn advance(&self, index: usize) -> usize {
        (index + 1) % self.values.len()
    }
}
