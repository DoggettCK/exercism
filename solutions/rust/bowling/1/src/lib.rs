#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    NotEnoughPinsLeft,
    GameComplete,
}

#[derive(Default, Debug)]
pub struct BowlingGame {
    rolls: Vec<u16>,
    complete: bool,
    frame: usize,
    pending: Option<u16>,
    bonus_left: u8,
}

impl BowlingGame {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn roll(&mut self, pins: u16) -> Result<(), Error> {
        if self.complete {
            return Err(Error::GameComplete);
        }
        if pins > 10 || self.pending.is_some_and(|first| first + pins > 10) {
            return Err(Error::NotEnoughPinsLeft);
        }

        self.rolls.push(pins);
        // Bonus rolls
        if self.frame == 10 {
            // If first bonus roll isn't a strike, stay in pending
            // so the check above limits the second bonus roll.
            self.pending = if pins < 10 && self.pending.is_none() {
                Some(pins)
            } else {
                None
            };
            self.bonus_left -= 1;
            self.complete = self.bonus_left == 0;
            return Ok(());
        }

        let frame_over = match self.pending.take() {
            None if pins == 10 => Some(2), // Strike, frame over, 2 bonus rolls
            None => {
                self.pending = Some(pins); // first roll, frame not over
                None
            }
            Some(first) if first + pins == 10 => Some(1), // Spare, frame over, 1 bonus roll
            Some(_) => Some(0),                           // Open frame, frame over, no bonus rolls
        };

        if let Some(bonus) = frame_over {
            self.frame += 1;
            if self.frame == 10 {
                self.bonus_left = bonus;
                self.complete = bonus == 0;
            }
        }

        Ok(())
    }

    pub fn score(&self) -> Option<u16> {
        if !self.complete {
            return None;
        }
        let r = &self.rolls;
        let mut i = 0; // index of first roll of current frame
        let mut score = 0;
        for _ in 0..10 {
            if r[i] == 10 {
                // Strike
                score += 10 + r[i + 1] + r[i + 2];
                i += 1;
            } else if r[i] + r[i + 1] == 10 {
                // Spare
                score += 10 + r[i + 2];
                i += 2;
            } else {
                // Open frame
                score += r[i] + r[i + 1];
                i += 2;
            }
        }
        Some(score)
    }
}
