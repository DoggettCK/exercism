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
    let mut counts = [0; 6];
    for &die in &dice {
        counts[(die - 1) as usize] += 1;
    }
    match category {
        Category::Ones => counts[0],
        Category::Twos => counts[1] * 2,
        Category::Threes => counts[2] * 3,
        Category::Fours => counts[3] * 4,
        Category::Fives => counts[4] * 5,
        Category::Sixes => counts[5] * 6,
        Category::FullHouse => {
            if counts.contains(&3) && counts.contains(&2) {
                dice.iter().sum()
            } else {
                0
            }
        }
        Category::FourOfAKind => {
            if let Some((i, _)) = counts.iter().enumerate().find(|&(_, &c)| c >= 4) {
                (i as u8 + 1) * 4
            } else {
                0
            }
        }
        Category::LittleStraight => {
            if counts == [1, 1, 1, 1, 1, 0] {
                30
            } else {
                0
            }
        }
        Category::BigStraight => {
            if counts == [0, 1, 1, 1, 1, 1] {
                30
            } else {
                0
            }
        }
        Category::Choice => dice.iter().sum(),
        Category::Yacht => {
            if counts.contains(&5) {
                50
            } else {
                0
            }
        }
    }
}
