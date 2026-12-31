package queen_attack

Error :: enum {
	None,
	InvalidPosition,
	SameSquare,
	Unimplemented,
}

BOARD_SIZE :: 8
Queen :: [2]int

create :: proc(x, y: int) -> (Queen, Error) {
	queen := Queen{x, y}

	if x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE {
		return queen, .InvalidPosition
	}

	return queen, .None
}

can_attack :: proc(white, black: Queen) -> (bool, Error) {
	if white == black {
		return false, .SameSquare
	}

	return white.x == black.x ||
		white.y == black.y ||
		abs(white.x - black.x) == abs(white.y - black.y),
		.None
}
