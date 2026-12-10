#[derive(Debug, PartialEq, Eq)]
pub struct Dna {
    sequence: String,
}

#[derive(Debug, PartialEq, Eq)]
pub struct Rna {
    sequence: String,
}

impl Dna {
    pub fn new(dna: &str) -> Result<Self, usize> {
        if let Some(index) = dna
            .chars()
            .position(|c| !matches!(c, 'A' | 'C' | 'G' | 'T'))
        {
            return Err(index);
        }
        Ok(Self {
            sequence: dna.to_owned(),
        })
    }

    pub fn into_rna(self) -> Rna {
        Rna {
            sequence: self
                .sequence
                .chars()
                .map(|c| match c {
                    'A' => 'U',
                    'C' => 'G',
                    'G' => 'C',
                    'T' => 'A',
                    _ => unreachable!(),
                })
                .collect::<String>(),
        }
    }
}

impl Rna {
    pub fn new(rna: &str) -> Result<Rna, usize> {
        if let Some(index) = rna
            .chars()
            .position(|c| !matches!(c, 'A' | 'C' | 'G' | 'U'))
        {
            return Err(index);
        }
        Ok(Self {
            sequence: rna.to_owned(),
        })
    }
}
