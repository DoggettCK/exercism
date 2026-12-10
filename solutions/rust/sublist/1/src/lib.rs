#[derive(Debug, PartialEq, Eq)]
pub enum Comparison {
    Equal,
    Sublist,
    Superlist,
    Unequal,
}

pub fn sublist(first_list: &[i32], second_list: &[i32]) -> Comparison {
    use Comparison::*;
    match (first_list.len(), second_list.len()) {
        (0, 0) => Equal,
        (0, _) => Sublist,
        (_, 0) => Superlist,
        (a, b) if a == b && first_list == second_list => Equal,
        _ if first_list.len() < second_list.len()
            && second_list
                .windows(first_list.len())
                .any(|w| w == first_list) =>
        {
            Sublist
        }
        _ if first_list.len() > second_list.len()
            && first_list
                .windows(second_list.len())
                .any(|w| w == second_list) =>
        {
            Superlist
        }
        _ => Unequal,
    }
}
