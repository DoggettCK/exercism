use std::collections::BTreeMap;

pub fn transform(h: &BTreeMap<i32, Vec<char>>) -> BTreeMap<char, i32> {
    let mut output: BTreeMap<char, i32> = BTreeMap::new();

    for (&score, letters) in h {
        for letter in letters {
            output.insert(letter.to_ascii_lowercase(), score);
        }
    }
    output
}
