pub fn get_diamond(c: char) -> Vec<String> {
    let n = (c as u8 - b'A') as i32;

    (-n..=n)
        .map(|row| {
            let offset = n - row.abs();
            let letter = (b'A' + offset as u8) as char;
            (-n..=n)
                .map(|col| if col.abs() == offset { letter } else { ' ' })
                .collect()
        })
        .collect()
}
