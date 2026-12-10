// Sorted so each index is the complement of the other list
const DNA_NUCLEOTIDES: [char; 4] = ['A', 'C', 'G', 'T'];
const RNA_NUCLEOTIDES: [char; 4] = ['U', 'G', 'C', 'A'];

#[derive(Debug, PartialEq, Eq)]
pub struct Dna(String);

#[derive(Debug, PartialEq, Eq)]
pub struct Rna(String);

fn validate(sequence: &str, alphabet: &[char]) -> Result<String, usize> {
    match sequence.chars().position(|c| !alphabet.contains(&c)) {
        Some(index) => Err(index),
        None => Ok(sequence.to_owned()),
    }
}

impl Dna {
    pub fn new(dna: &str) -> Result<Self, usize> {
        validate(dna, &DNA_NUCLEOTIDES).map(Self)
    }

    pub fn into_rna(self) -> Rna {
        Rna(self
            .0
            .chars()
            .map(|c| {
                let index = DNA_NUCLEOTIDES
                    .iter()
                    .position(|&n| n == c)
                    .expect("DNA should only contain valid nucleotides");
                RNA_NUCLEOTIDES[index]
            })
            .collect())
    }
}

impl Rna {
    pub fn new(rna: &str) -> Result<Self, usize> {
        validate(rna, &RNA_NUCLEOTIDES).map(Self)
    }
}
