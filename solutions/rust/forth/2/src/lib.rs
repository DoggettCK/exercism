use std::collections::HashMap;

pub type Value = i32;
pub type Result = std::result::Result<(), Error>;

#[derive(Clone, Copy)]
enum Op {
    Push(Value),
    Call(usize), // index into `definitions` vector
    Add,
    Sub,
    Mul,
    Div,
    Dup,
    Drop,
    Swap,
    Over,
}

#[derive(Default)]
pub struct Forth {
    stack: Vec<Value>,
    definitions: Vec<Vec<Op>>,     // append-only, index == definition ID
    names: HashMap<String, usize>, // maps name to definition ID of latest definition
}

#[derive(Debug, PartialEq, Eq)]
pub enum Error {
    DivisionByZero,
    StackUnderflow,
    UnknownWord,
    InvalidWord,
}

impl Forth {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn stack(&self) -> &[Value] {
        &self.stack
    }

    pub fn eval(&mut self, input: &str) -> Result {
        let lower = input.to_lowercase();
        let mut tokens = lower.split_whitespace();

        while let Some(token) = tokens.next() {
            match token {
                ":" => self.define(&mut tokens)?,
                _ => {
                    let op = self.compile_token(token)?;
                    self.execute(op)?;
                }
            }
        }
        Ok(())
    }

    fn pop(&mut self) -> std::result::Result<Value, Error> {
        self.stack.pop().ok_or(Error::StackUnderflow)
    }

    fn pop2(&mut self) -> std::result::Result<(Value, Value), Error> {
        let b = self.pop()?;
        let a = self.pop()?;
        Ok((a, b))
    }

    fn define<'a>(&mut self, tokens: &mut impl Iterator<Item = &'a str>) -> Result {
        let name = tokens.next().ok_or(Error::InvalidWord)?;
        if name.parse::<Value>().is_ok() {
            return Err(Error::InvalidWord);
        }

        let mut body = vec![];
        loop {
            match tokens.next() {
                Some(";") => break,
                Some(token) => body.push(self.compile_token(token)?),
                None => return Err(Error::InvalidWord),
            }
        }

        let id = self.definitions.len();
        self.definitions.push(body);
        self.names.insert(name.to_string(), id);

        Ok(())
    }

    fn compile_token(&self, token: &str) -> std::result::Result<Op, Error> {
        // numbers compile to push operations
        if let Ok(value) = token.parse::<Value>() {
            return Ok(Op::Push(value));
        }

        // if the token is a user-defined word, compile to a call operation
        if let Some(&definition_id) = self.names.get(token) {
            return Ok(Op::Call(definition_id));
        }

        // otherwise, it must be a built-in operator or unknown
        match token {
            "+" => Ok(Op::Add),
            "-" => Ok(Op::Sub),
            "*" => Ok(Op::Mul),
            "/" => Ok(Op::Div),
            "dup" => Ok(Op::Dup),
            "drop" => Ok(Op::Drop),
            "swap" => Ok(Op::Swap),
            "over" => Ok(Op::Over),
            _ => Err(Error::UnknownWord),
        }
    }

    fn execute(&mut self, op: Op) -> Result {
        match op {
            Op::Push(value) => self.stack.push(value),
            Op::Call(definition_id) => {
                for i in 0..self.definitions[definition_id].len() {
                    let op = self.definitions[definition_id][i];
                    self.execute(op)?;
                }
            }
            Op::Add => {
                let (a, b) = self.pop2()?;
                self.stack.push(a + b);
            }
            Op::Sub => {
                let (a, b) = self.pop2()?;
                self.stack.push(a - b);
            }
            Op::Mul => {
                let (a, b) = self.pop2()?;
                self.stack.push(a * b);
            }
            Op::Div => {
                let (a, b) = self.pop2()?;
                if b == 0 {
                    return Err(Error::DivisionByZero);
                }
                self.stack.push(a / b);
            }
            Op::Dup => {
                let a = self.pop()?;
                self.stack.extend([a, a]);
            }
            Op::Drop => {
                self.pop()?;
            }
            Op::Swap => {
                let (a, b) = self.pop2()?;
                self.stack.extend([b, a]);
            }
            Op::Over => {
                let (a, b) = self.pop2()?;
                self.stack.extend([a, b, a]);
            }
        }
        Ok(())
    }
}
