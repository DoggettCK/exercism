pub fn map<T, U>(input: Vec<T>, mut f: impl FnMut(T) -> U) -> Vec<U> {
    let mut output = Vec::with_capacity(input.len());
    for item in input {
        output.push(f(item));
    }
    output
}
