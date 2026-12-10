package darts

INNER_RADIUS_SQUARED :: 1.0
MIDDLE_RADIUS_SQUARED :: 25.0
OUTER_RADIUS_SQUARED :: 100.0

score :: proc(x, y: f64) -> int {
	distance_squared := x * x + y * y

	if distance_squared <= INNER_RADIUS_SQUARED {
		return 10
	}
	if distance_squared <= MIDDLE_RADIUS_SQUARED {
		return 5
	}
	if distance_squared <= OUTER_RADIUS_SQUARED {
		return 1
	}
	return 0
}
