package bob

import "core:strings"
import "core:unicode"

response :: proc(input: string) -> string {
	trimmed := strings.trim_space(input)

	if len(trimmed) == 0 {
		return "Fine. Be that way!"
	}

	has_letter, has_lower: bool

	for r in trimmed {
		if unicode.is_lower(r) {
			has_lower = true
			has_letter = true
		}
		if unicode.is_upper(r) {
			has_letter = true
		}
	}

	is_shouting := has_letter && !has_lower
	is_question := strings.ends_with(trimmed, "?")

	switch {
	case is_shouting && is_question:
		return "Calm down, I know what I'm doing!"

	case is_shouting:
		return "Whoa, chill out!"
	case is_question:
		return "Sure."
	case:
		return "Whatever."
	}
}
