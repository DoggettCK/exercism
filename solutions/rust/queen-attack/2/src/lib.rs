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
        let board = 0..8;
        (board.contains(&x) && board.contains(&y)).then_some(Self { x, y })
    }

    fn attacks(&self, other: &Self) -> bool {
        let dx = (self.x - other.x).abs();
        let dy = (self.y - other.y).abs();
        dx == 0 || dy == 0 || dx == dy
    }
}

impl Queen {
    pub fn new(position: ChessPosition) -> Self {
        Queen { position }
    }

    pub fn can_attack(&self, other: &Queen) -> bool {
        self.position.attacks(&other.position)
    }
}
