use std::io::{Read, Result, Write};

pub struct ReadStats<R> {
    inner: R,
    bytes_count: usize,
    reads_count: usize,
}

impl<R: Read> ReadStats<R> {
    pub fn new(inner: R) -> Self {
        Self {
            inner,
            bytes_count: 0,
            reads_count: 0,
        }
    }

    pub fn get_ref(&self) -> &R {
        &self.inner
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
        let bytes_read = self.inner.read(buf)?;
        self.bytes_count += bytes_read;
        self.reads_count += 1;
        Ok(bytes_read)
    }
}

pub struct WriteStats<W> {
    inner: W,
    bytes_count: usize,
    writes_count: usize,
}

impl<W: Write> WriteStats<W> {
    pub fn new(inner: W) -> Self {
        Self {
            inner,
            bytes_count: 0,
            writes_count: 0,
        }
    }

    pub fn get_ref(&self) -> &W {
        &self.inner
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
        let bytes_written = self.inner.write(buf)?;
        self.bytes_count += bytes_written;
        self.writes_count += 1;
        Ok(bytes_written)
    }

    fn flush(&mut self) -> Result<()> {
        self.inner.flush()
    }
}
