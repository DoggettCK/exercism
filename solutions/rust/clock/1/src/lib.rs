use std::fmt;

const HOURS_PER_DAY: i32 = 24;
const MINUTES_PER_HOUR: i32 = 60;
const MINUTES_PER_DAY: i32 = HOURS_PER_DAY * MINUTES_PER_HOUR;

#[derive(Debug, PartialEq, Eq)]
pub struct Clock {
    minutes: i32,
}

impl Clock {
    pub fn new(hours: i32, minutes: i32) -> Self {
        let mut total_minutes: i32 = (hours * MINUTES_PER_HOUR + minutes) % MINUTES_PER_DAY;
        total_minutes += MINUTES_PER_DAY; // possible to be negative at this point, so add a day
        total_minutes %= MINUTES_PER_DAY; // then mod that day back out

        Clock {
            minutes: total_minutes,
        }
    }

    pub fn add_minutes(&self, minutes: i32) -> Self {
        Clock::new(0, self.minutes + minutes)
    }
}

impl fmt::Display for Clock {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(
            f,
            "{:02}:{:02}",
            (self.minutes / MINUTES_PER_HOUR) % HOURS_PER_DAY,
            self.minutes % MINUTES_PER_HOUR
        )
    }
}
