type Domino = (u8, u8);

pub fn chain(input: &[Domino]) -> Option<Vec<Domino>> {
    if input.is_empty() {
        return Some(vec![]);
    }

    let mut used = vec![false; input.len()];
    let mut path = vec![input[0]];

    used[0] = true;

    extend(input, &mut used, &mut path).then_some(path)
}

fn extend(dominoes: &[Domino], used: &mut [bool], path: &mut Vec<Domino>) -> bool {
    let open_end = path.last().expect("path is never empty").1;

    if path.len() == dominoes.len() {
        // Every domino placed, does the loop close?
        return path[0].0 == open_end;
    }

    for (i, &(a, b)) in dominoes.iter().enumerate() {
        if used[i] {
            continue;
        }

        let oriented = if a == open_end {
            (a, b)
        } else if b == open_end {
            (b, a)
        } else {
            continue;
        };

        used[i] = true;
        path.push(oriented);

        if extend(dominoes, used, path) {
            return true;
        }

        // backtrack
        path.pop();
        used[i] = false;
    }

    false
}
