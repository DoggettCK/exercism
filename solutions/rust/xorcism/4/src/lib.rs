use std::borrow::Borrow;
#[cfg(feature = "io")]
use std::io::{self, Read, Write};

/// A munger which XORs a key with some data
#[derive(Clone)]
pub struct Xorcism<'a> {
    key: &'a [u8],
    position: usize,
}

impl<'a> Xorcism<'a> {
    /// Create a new Xorcism munger from a key
    ///
    /// Should accept anything which has a cheap conversion to a byte slice.
    pub fn new<Key: AsRef<[u8]> + ?Sized>(key: &'a Key) -> Self {
        Self {
            key: key.as_ref(),
            position: 0,
        }
    }

    /// XOR each byte of the input buffer with a byte from the key.
    ///
    /// Note that this is stateful: repeated calls are likely to produce different results,
    /// even with identical inputs.
    pub fn munge_in_place(&mut self, data: &mut [u8]) {
        for byte in data {
            *byte = self.munge_byte(*byte);
        }
    }

    /// XOR each byte of the data with a byte from the key.
    ///
    /// Note that this is stateful: repeated calls are likely to produce different results,
    /// even with identical inputs.
    ///
    /// Should accept anything which has a cheap conversion to a byte iterator.
    /// Shouldn't matter whether the byte iterator's values are owned or borrowed.
    pub fn munge<Data>(&mut self, data: Data) -> impl Iterator<Item = u8>
    where
        Data: IntoIterator,
        Data::Item: Borrow<u8>,
    {
        data.into_iter()
            .map(move |byte| self.munge_byte(*byte.borrow()))
    }

    fn munge_byte(&mut self, byte: u8) -> u8 {
        let key_byte = self.key[self.position];
        self.position = (self.position + 1) % self.key.len();
        byte ^ key_byte
    }

    #[cfg(feature = "io")]
    /// Wrap a reader in a Xorcism reader which will munge the data as it is read.
    pub fn reader(self, reader: impl Read) -> impl Read {
        Reader {
            xorcism: self,
            reader,
        }
    }

    #[cfg(feature = "io")]
    /// Wrap a writer in a Xorcism writer which will munge the data as it is written.
    pub fn writer(self, writer: impl Write) -> impl Write {
        Writer {
            xorcism: self,
            writer,
        }
    }
}

#[cfg(feature = "io")]
struct Reader<'a, R> {
    xorcism: Xorcism<'a>,
    reader: R,
}

#[cfg(feature = "io")]
impl<R: Read> Read for Reader<'_, R> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        let bytes_read = self.reader.read(buf)?;
        self.xorcism.munge_in_place(&mut buf[..bytes_read]);
        Ok(bytes_read)
    }
}

#[cfg(feature = "io")]
struct Writer<'a, W> {
    xorcism: Xorcism<'a>,
    writer: W,
}

#[cfg(feature = "io")]
impl<W: Write> Write for Writer<'_, W> {
    fn write(&mut self, buf: &[u8]) -> io::Result<usize> {
        let mut buffer = [0u8; 1024];
        let len = buf.len().min(buffer.len());
        let chunk = &mut buffer[..len];
        chunk.copy_from_slice(&buf[..len]);
        self.xorcism.munge_in_place(chunk);
        self.writer.write_all(chunk)?;
        Ok(len)
    }

    fn flush(&mut self) -> io::Result<()> {
        self.writer.flush()
    }
}
