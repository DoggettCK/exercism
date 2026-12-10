package line_up

import "core:fmt"

format :: proc(name: string, number: int) -> string {
	return fmt.aprintf(
		"{}, you are the {}{} customer we serve today. Thank you!",
		name,
		number,
		suffix(number),
	)
}

@(private = "file")
suffix :: proc(n: int) -> string {
	switch n % 100 {
	case 11, 12, 13:
		return "th"
	case:
		switch n % 10 {
		case 1:
			return "st"
		case 2:
			return "nd"
		case 3:
			return "rd"
		}
	}

	return "th"
}
