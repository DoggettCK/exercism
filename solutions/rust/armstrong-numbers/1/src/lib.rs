pub fn is_armstrong_number(num: u32) -> bool {
    let mut digits: Vec<u32> = vec![];
    let mut n = num;

    while n > 0 {
        digits.push(n % 10);
        n /= 10;
    }

    let l: u32 = digits.len().try_into().unwrap();

    digits.iter().map(|x| u32::pow(*x, l)).sum::<u32>() == num
}
