package acronym

import "core:strings"
import "core:unicode"

abbreviate :: proc(phrase: string) -> string {
	sb := strings.builder_make()
	defer strings.builder_destroy(&sb)

	for r, i in phrase {
		if is_word_start(phrase, i) {
			strings.write_rune(&sb, r)
		}
	}

	return strings.to_upper(strings.to_string(sb))
}

@(private = "file")
is_word_start :: proc(phrase: string, idx: int) -> bool {
	if !unicode.is_alpha(rune(phrase[idx])) {
		return false
	}

	if idx == 0 {
		return true
	}

	prev := phrase[idx - 1]

	return !unicode.is_alpha(rune(prev)) && prev != '\''
}
