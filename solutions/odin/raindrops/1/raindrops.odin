package raindrops

import "core:fmt"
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
			fmt.sbprintf(&sb, drop.sound)
		}
	}

	if strings.builder_len(sb) == 0 {
		fmt.sbprintf(&sb, "%d", number)
	}

	return strings.to_string(sb)
}
