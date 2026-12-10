#[derive(Debug)]
pub enum Category {
    Ones,
    Twos,
    Threes,
    Fours,
    Fives,
    Sixes,
    FullHouse,
    FourOfAKind,
    LittleStraight,
    BigStraight,
    Choice,
    Yacht,
}

type Dice = [u8; 5];

pub fn score(dice: Dice, category: Category) -> u8 {
    use Category::*;

    let mut counts = [0u8; 6];

    for &die in &dice {
        counts[(die - 1) as usize] += 1;
    }

    let face = |n: u8| counts[(n - 1) as usize] * n;
    let total: u8 = dice.iter().sum();

    match category {
        Ones => face(1),
        Twos => face(2),
        Threes => face(3),
        Fours => face(4),
        Fives => face(5),
        Sixes => face(6),
        FullHouse if counts.contains(&3) && counts.contains(&2) => total,
        FourOfAKind => counts
            .iter()
            .position(|&c| c >= 4)
            .map_or(0, |i| (i as u8 + 1) * 4),
        LittleStraight if counts == [1, 1, 1, 1, 1, 0] => 30,
        BigStraight if counts == [0, 1, 1, 1, 1, 1] => 30,
        Choice => total,
        Yacht if counts.contains(&5) => 50,
        _ => 0,
    }
}
