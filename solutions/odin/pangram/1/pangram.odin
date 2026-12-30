package pangram

import "core:unicode"

LetterSet :: bit_set['a' ..= 'z']

is_pangram :: proc(str: string) -> bool {
	letters := LetterSet{}

	for r in str {
		if 'a' <= r && r <= 'z' {
			letters += {r}
		}
		if 'A' <= r && r <= 'Z' {
			letters += {unicode.to_lower(r)}

		}
	}

	return card(letters) == 26
}
