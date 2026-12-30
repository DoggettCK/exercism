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
	if unicode.is_number(r) {
		return r
	}

	return 'a' + ('z' - unicode.to_lower(r))
}

// The caller owns the returned string and must delete it.
@(private = "file")
transcode :: proc(input: string, group_size: int) -> string {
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
