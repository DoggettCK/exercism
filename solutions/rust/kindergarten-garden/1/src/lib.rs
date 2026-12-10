const STUDENTS: [&str; 12] = [
    "Alice", "Bob", "Charlie", "David", "Eve", "Fred", "Ginny", "Harriet", "Ileana", "Joseph",
    "Kincaid", "Larry",
];

pub fn plants(diagram: &str, student: &str) -> Vec<&'static str> {
    let index = STUDENTS.iter().position(|&s| s == student).unwrap();
    let mut rows = diagram.lines();
    let (top, bottom) = (rows.next().unwrap(), rows.next().unwrap());

    top.as_bytes()
        .chunks(2)
        .zip(bottom.as_bytes().chunks(2))
        .nth(index)
        .map(|(t, b)| {
            t.iter()
                .chain(b)
                .map(|&c| match c {
                    b'C' => "clover",
                    b'G' => "grass",
                    b'R' => "radishes",
                    b'V' => "violets",
                    _ => unreachable!(),
                })
                .collect()
        })
        .unwrap_or_default()
}
