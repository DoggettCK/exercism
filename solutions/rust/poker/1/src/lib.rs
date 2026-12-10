use std::collections::HashMap;

#[derive(Debug, PartialEq, Eq, PartialOrd, Ord)]
enum HandRank {
    HighCard,
    OnePair,
    TwoPair,
    ThreeOfAKind,
    Straight,
    Flush,
    FullHouse,
    FourOfAKind,
    StraightFlush,
    RoyalFlush,
}

#[derive(Debug, PartialEq, Eq, PartialOrd, Ord)]
pub struct Score {
    category: HandRank,
    tiebreaker: Vec<u8>,
}

/// Given a list of poker hands, return a list of those hands which win.
///
/// Note the type signature: this function should return _the same_ reference to
/// the winning hand(s) as were passed in, not reconstructed strings which happen to be equal.
pub fn winning_hands<'a>(hands: &[&'a str]) -> Vec<&'a str> {
    let scored: Vec<(&'a str, Score)> = hands.iter().map(|&hand| (hand, score(hand))).collect();

    let Some(max_score) = scored.iter().map(|(_, score)| score).max() else {
        return vec![];
    };

    scored
        .iter()
        .filter(|(_, s)| s == max_score)
        .map(|&(hand, _)| hand)
        .collect()
}

fn score(hand: &str) -> Score {
    let cards: Vec<(u8, char)> = hand.split_whitespace().map(parse_card).collect();

    let is_flush = cards.iter().all(|&(_, suit)| suit == cards[0].1);
    let groups = rank_groups(&cards);

    let pattern: Vec<usize> = groups.iter().map(|&(count, _)| count).collect();
    let mut tiebreaker: Vec<u8> = groups.iter().map(|&(_, rank)| rank).collect();

    if tiebreaker == [14, 5, 4, 3, 2] {
        tiebreaker = vec![5, 4, 3, 2, 1];
    }

    let category = categorize(is_flush, &pattern, &tiebreaker);

    Score {
        category,
        tiebreaker,
    }
}

fn parse_card(card: &str) -> (u8, char) {
    let mut chars = card.chars();
    let suit = chars.next_back().expect("invalid suit");
    let rank: u8 = match chars.as_str() {
        "J" => 11,
        "Q" => 12,
        "K" => 13,
        "A" => 14,
        n => n.parse().expect("invalid rank"),
    };
    (rank, suit)
}

fn rank_groups(cards: &[(u8, char)]) -> Vec<(usize, u8)> {
    let mut counts: HashMap<u8, usize> = HashMap::new();
    for &(rank, _) in cards {
        *counts.entry(rank).or_insert(0) += 1;
    }

    let mut groups: Vec<(usize, u8)> = counts
        .into_iter()
        .map(|(rank, count)| (count, rank))
        .collect();
    groups.sort_unstable_by(|a, b| b.cmp(a));
    groups
}

fn categorize(is_flush: bool, pattern: &[usize], ranks: &[u8]) -> HandRank {
    let is_straight = pattern.len() == 5 && ranks[0] - ranks[4] == 4;

    match (is_straight, is_flush, pattern) {
        (true, true, _) if ranks[0] == 14 => HandRank::RoyalFlush,
        (true, true, _) => HandRank::StraightFlush,
        (_, _, [4, 1]) => HandRank::FourOfAKind,
        (_, _, [3, 2]) => HandRank::FullHouse,
        (_, true, _) => HandRank::Flush,
        (true, false, _) => HandRank::Straight,
        (_, _, [3, 1, 1]) => HandRank::ThreeOfAKind,
        (_, _, [2, 2, 1]) => HandRank::TwoPair,
        (_, _, [2, 1, 1, 1]) => HandRank::OnePair,
        _ => HandRank::HighCard,
    }
}
