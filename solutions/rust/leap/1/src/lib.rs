pub fn is_leap_year(year: u64) -> bool {
    let mods: Vec<u64> = [4, 100, 400].iter().map(|x| year % x).collect();
    match &mods[..] {
        [0, 0, 0] => true,
        [0, 0, _] => false,
        [0, _, _] => true,
        _ => false,
    }
}
