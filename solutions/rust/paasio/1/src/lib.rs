use std::io::{Read, Result, Write};

pub struct ReadStats<R> {
    read_io: R,
    bytes_count: usize,
    reads_count: usize,
}

impl<R: Read> ReadStats<R> {
    pub fn new(wrapped: R) -> ReadStats<R> {
        Self {
            read_io: wrapped,
            bytes_count: 0,
            reads_count: 0,
        }
    }

    pub fn get_ref(&self) -> &R {
        &self.read_io
    }

    pub fn bytes_through(&self) -> usize {
        self.bytes_count
    }

    pub fn reads(&self) -> usize {
        self.reads_count
    }
}

impl<R: Read> Read for ReadStats<R> {
    fn read(&mut self, buf: &mut [u8]) -> Result<usize> {
        let read_count = self.read_io.read(buf)?;
        self.bytes_count += read_count;
        self.reads_count += 1;
        Ok(read_count)
    }
}

pub struct WriteStats<W> {
    write_io: W,
    bytes_count: usize,
    writes_count: usize,
}

impl<W: Write> WriteStats<W> {
    // _wrapped is ignored because W is not bounded on Debug or Display and therefore
    // can't be passed through format!(). For actual implementation you will likely
    // wish to remove the leading underscore so the variable is not ignored.
    pub fn new(wrapped: W) -> WriteStats<W> {
        Self {
            write_io: wrapped,
            bytes_count: 0,
            writes_count: 0,
        }
    }

    pub fn get_ref(&self) -> &W {
        &self.write_io
    }

    pub fn bytes_through(&self) -> usize {
        self.bytes_count
    }

    pub fn writes(&self) -> usize {
        self.writes_count
    }
}

impl<W: Write> Write for WriteStats<W> {
    fn write(&mut self, buf: &[u8]) -> Result<usize> {
        let write_count = self.write_io.write(buf)?;
        self.bytes_count += write_count;
        self.writes_count += 1;
        Ok(write_count)
    }

    fn flush(&mut self) -> Result<()> {
        Ok(())
    }
}
