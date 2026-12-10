package darts

Score :: struct {
	radius: f64,
	value:  int,
}

SCORES :: [?]Score{{1.0, 10}, {5.0, 5}, {10.0, 1}}
NO_SCORE :: 0

score :: proc(x, y: f64) -> int {
	distance_squared := x * x + y * y

	for s in SCORES {
		if distance_squared <= s.radius * s.radius {
			return s.value
		}
	}

	return NO_SCORE
}
