pub fn build_proverb(list: &[&str]) -> String {
    if list.is_empty() {
        return String::new();
    }

    let mut v = vec![];
    let first = list.first().unwrap();
    for window in list.windows(2) {
        v.push(format!(
            "For want of a {} the {} was lost.",
            window[0], window[1]
        ));
    }
    v.push(format!("And all for the want of a {}.", first));
    v.join("\n")
}
