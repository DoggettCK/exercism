pub struct CircularBuffer<T> {
    values: Vec<Option<T>>,
    capacity: usize,
    read_index: usize,
    write_index: usize,
    is_full: bool,
    is_empty: bool,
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
            capacity,
            read_index: 0,
            write_index: 0,
            is_full: false,
            is_empty: true,
        }
    }

    pub fn write(&mut self, element: T) -> Result<(), Error> {
        if self.is_full {
            return Err(Error::FullBuffer);
        }

        self.values[self.write_index] = Some(element);
        {
            let this = &mut *self;
            this.write_index = (this.write_index + 1) % this.capacity;
        };
        self.is_empty = false;

        if self.write_index == self.read_index {
            self.is_full = true;
        }

        Ok(())
    }

    pub fn read(&mut self) -> Result<T, Error> {
        if self.is_empty {
            return Err(Error::EmptyBuffer);
        }

        let element = self.values[self.read_index]
            .take()
            .ok_or(Error::EmptyBuffer)?;

        {
            let this = &mut *self;
            this.read_index = (this.read_index + 1) % this.capacity;
        };
        self.is_full = false;

        if self.read_index == self.write_index {
            self.is_empty = true;
        }

        Ok(element)
    }

    pub fn clear(&mut self) {
        while self.read().is_ok() {}
    }

    pub fn overwrite(&mut self, element: T) {
        if self.is_full {
            let _ = self.read(); // Discard the oldest element
        }

        let _ = self.write(element); // Write the new element
    }
}
