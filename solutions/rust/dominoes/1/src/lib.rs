pub fn chain(input: &[(u8, u8)]) -> Option<Vec<(u8, u8)>> {
    if input.is_empty() {
        return Some(vec![]);
    }

    let n = input.len();
    let mut used = vec![false; n];
    let mut path = vec![];

    used[0] = true;
    path.push(input[0]);

    if extend(input, &mut used, &mut path) {
        Some(path)
    } else {
        None
    }
}

fn extend(dominoes: &[(u8, u8)], used: &mut [bool], path: &mut Vec<(u8, u8)>) -> bool {
    let open_end = path.last().unwrap().1;

    if path.len() == dominoes.len() {
        // Every domino placed, does the loop close?
        return path.first().unwrap().0 == open_end;
    }

    for i in 0..dominoes.len() {
        if used[i] {
            continue;
        }

        let (a, b) = dominoes[i];
        let mut oriented: (u8, u8) = (a, b);

        if a == open_end {
        } else if b == open_end {
            // flip the domino to match the open end
            oriented = (b, a);
        } else {
            // doesn't fit
            continue;
        }

        used[i] = true;
        path.push(oriented);

        if extend(dominoes, used, path) {
            // only returns true if a valid chain is found
            return true;
        }

        // backtrack
        path.pop();
        used[i] = false;
    }

    false
}
