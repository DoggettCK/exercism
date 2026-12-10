package line_up

import "core:fmt"

format :: proc(name: string, number: int) -> string {
	ordinal := "th"

	switch number % 10 {
	case 1:
		if number % 100 != 11 {
			ordinal = "st"
		}
	case 2:
		if number % 100 != 12 {
			ordinal = "nd"
		}
	case 3:
		if number % 100 != 13 {
			ordinal = "rd"
		}
	}

	return fmt.aprintf(
		"{}, you are the {}{} customer we serve today. Thank you!",
		name,
		number,
		ordinal,
	)
}
