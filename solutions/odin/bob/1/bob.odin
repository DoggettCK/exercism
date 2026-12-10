package bob

import "core:strings"

response :: proc(input: string) -> string {
	trimmed := strings.trim_space(input)

	if len(trimmed) == 0 {
		return "Fine. Be that way!"
	}

	has_upper := false
	has_lower := false
	contains_letters := false
	is_question := strings.ends_with(trimmed, "?")

	for r, _i in trimmed {
		if (r >= 'a' && r <= 'z') {
			has_lower = true
			contains_letters = true
		}
		if (r >= 'A' && r <= 'Z') {
			has_upper = true
			contains_letters = true
		}
	}

	is_shouting := has_upper && !has_lower

	if (is_shouting && is_question) {
		return "Calm down, I know what I'm doing!"
	}

	if (is_shouting) {
		return "Whoa, chill out!"
	}

	if (is_question) {
		return "Sure."
	}

	return "Whatever."
}
