package atbash_cipher

import "core:strings"
import "core:unicode"

CHUNK_SIZE :: 5

encode :: proc(sentence: string) -> string {
	return transcode(sentence, CHUNK_SIZE)
}

decode :: proc(sentence: string) -> string {
	return transcode(sentence, 0)
}

@(private = "file")
atbash_char :: proc(r: rune) -> rune {
	if unicode.is_alpha(r) {
		lower_r := unicode.to_lower(r)

		return 'a' + ('z' - lower_r)

	}
	return r
}

@(private = "file")
transcode :: proc(input: string, group_size: int) -> string {
	length := len(input)
	max_spaces := 0

	if group_size > 0 {
		max_spaces = length / group_size
	}

	sb := strings.builder_make()

	written := 0

	for r in input {
		if !unicode.is_number(r) && !unicode.is_alpha(r) {
			continue
		}

		if group_size > 0 && written > 0 && written % group_size == 0 {
			strings.write_rune(&sb, ' ')
		}
		strings.write_rune(&sb, atbash_char(r))
		written += 1

	}

	return strings.to_string(sb)
}
