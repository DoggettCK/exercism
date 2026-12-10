use std::collections::BTreeMap;

pub fn transform(h: &BTreeMap<i32, Vec<char>>) -> BTreeMap<char, i32> {
    let mut output: BTreeMap<char, i32> = BTreeMap::new();

    h.iter()
        .flat_map(|(&score, letters)| {
            letters
                .iter()
                .map(move |letter| (letter.to_ascii_lowercase(), score))
        })
        .collect()
}
