package raindrops

import "core:strings"

Drop :: struct {
	factor: int,
	sound:  string,
}

DROPS :: [?]Drop{{3, "Pling"}, {5, "Plang"}, {7, "Plong"}}

convert :: proc(number: int) -> string {
	sb := strings.builder_make()

	for drop in DROPS {
		if number % drop.factor == 0 {
			strings.write_string(&sb, drop.sound)
		}
	}

	if len(sb.buf) == 0 {
		strings.write_int(&sb, number)
	}

	return strings.to_string(sb)
}
