package isogram

import "core:strings"

LETTERS :: bit_set['a' ..= 'z']

is_isogram :: proc(word: string) -> bool {
	chars := LETTERS{}
	lower := strings.to_lower(word)
	defer delete(lower)

	for r in lower {
		if r < 'a' || r > 'z' {
			continue
		}

		if r in chars {
			return false
		}

		chars += {r}
	}

	return true
}
