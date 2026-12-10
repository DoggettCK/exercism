#[derive(Clone, Copy)]
enum Action {
    Wink = 1,
    DoubleBlink = 2,
    CloseYourEyes = 4,
    Jump = 8,
}
const REVERSE: u8 = 16;

pub fn actions(n: u8) -> Vec<&'static str> {
    let mut result = Vec::new();
    let flags = [
        (Action::Wink, "wink"),
        (Action::DoubleBlink, "double blink"),
        (Action::CloseYourEyes, "close your eyes"),
        (Action::Jump, "jump"),
    ];
    for (action, name) in flags.iter() {
        if is_bit_set(n, *action as u8) {
            result.push(*name);
        }
    }
    if is_bit_set(n, REVERSE) {
        result.reverse();
    }
    result
}

fn is_bit_set(n: u8, bit: u8) -> bool {
    n & bit != 0
}
