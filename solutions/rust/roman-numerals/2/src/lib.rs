use std::fmt::{Display, Formatter, Result};

pub struct Roman {
    num: u32,
}

impl Display for Roman {
    fn fmt(&self, f: &mut Formatter<'_>) -> Result {
        let mut n = self.num;
        let mut s: String = String::new();
        while n > 0 {
            if n >= 1000 {
                s.push('M');
                n -= 1000;
            } else if n >= 900 {
                s.push_str("CM");
                n -= 900;
            } else if n >= 500 {
                s.push('D');
                n -= 500;
            } else if n >= 400 {
                s.push_str("CD");
                n -= 400;
            } else if n >= 100 {
                s.push('C');
                n -= 100;
            } else if n >= 90 {
                s.push_str("XC");
                n -= 90;
            } else if n >= 50 {
                s.push('L');
                n -= 50;
            } else if n >= 40 {
                s.push_str("XL");
                n -= 40;
            } else if n >= 10 {
                s.push('X');
                n -= 10;
            } else if n >= 9 {
                s.push_str("IX");
                n -= 9;
            } else if n >= 5 {
                s.push('V');
                n -= 5;
            } else if n >= 4 {
                s.push_str("IV");
                n -= 4;
            } else {
                s.push('I');
                n -= 1;
            }
        }

        f.write_str(&s)
    }
}

impl From<u32> for Roman {
    fn from(num: u32) -> Self {
        Roman { num }
    }
}
