package isogram

import "core:unicode"

is_isogram :: proc(word: string) -> bool {
	chars: bit_set['a' ..= 'z']

	for r in word {
		if !unicode.is_alpha(r) {
			continue
		}

		if unicode.to_lower(r) in chars {
			return false
		}

		chars += {unicode.to_lower(r)}
	}

	return true
}
