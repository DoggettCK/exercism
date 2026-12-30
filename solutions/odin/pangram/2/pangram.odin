package pangram

import "core:unicode"

LetterSet :: bit_set['a' ..= 'z']

is_pangram :: proc(str: string) -> bool {
	letters := LetterSet{}

	for r in str {
		lower := unicode.to_lower(r)
		if 'a' <= lower && lower <= 'z' {
			letters += {lower}
		}
	}

	return card(letters) == 26
}
