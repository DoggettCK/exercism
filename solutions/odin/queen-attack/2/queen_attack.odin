package queen_attack

Error :: enum {
	None,
	InvalidPosition,
	SameSquare,
}

BOARD_SIZE :: 8
Queen :: [2]int

@(private = "file")
in_bounds :: proc(x: int, y: int) -> bool {
	return 0 <= x && x < BOARD_SIZE && 0 <= y && y < BOARD_SIZE
}

create :: proc(x, y: int) -> (Queen, Error) {
	if in_bounds(x, y) {
		return Queen{x, y}, .None
	}

	return {}, .InvalidPosition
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
