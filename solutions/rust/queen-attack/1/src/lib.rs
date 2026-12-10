#[derive(Debug)]
pub struct ChessPosition {
    x: i32,
    y: i32,
}

#[derive(Debug)]
pub struct Queen {
    position: ChessPosition,
}

impl ChessPosition {
    pub fn new(x: i32, y: i32) -> Option<Self> {
        ChessPosition { x, y }.validate()
    }

    fn validate(self) -> Option<Self> {
        if self.x < 0 || self.x > 7 || self.y < 0 || self.y > 7 {
            None
        } else {
            Some(self)
        }
    }

    fn same_diagonal(&self, other: &ChessPosition) -> bool {
        (self.x - other.x).abs() == (self.y - other.y).abs()
    }
}

impl Queen {
    pub fn new(position: ChessPosition) -> Self {
        Queen { position }
    }

    pub fn can_attack(&self, other: &Queen) -> bool {
        self.position.x == other.position.x
            || self.position.y == other.position.y
            || self.position.same_diagonal(&other.position)
    }
}
