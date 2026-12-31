package diamond

import "core:strings"

rows :: proc(letter: rune) -> string {
	sb := strings.builder_make()

	n := int(letter - 'A')
	size := 2 * n + 1

	for i in 0 ..< size {
		if i > 0 {
			strings.write_byte(&sb, '\n')
		}

		offset := n - abs(n - i)
		n_minus_offset := n - offset
		n_plus_offset := n + offset

		if n_minus_offset == n_plus_offset {
			for _ in 0 ..< n_minus_offset {
				strings.write_byte(&sb, ' ')
			}
			strings.write_rune(&sb, rune('A' + offset))
			for _ in 0 ..< n_minus_offset {
				strings.write_byte(&sb, ' ')
			}
		} else {
			for _ in 0 ..< n_minus_offset {
				strings.write_byte(&sb, ' ')
			}
			strings.write_rune(&sb, rune('A' + offset))
			for _ in 0 ..< 2 * offset - 1 {
				strings.write_byte(&sb, ' ')
			}
			strings.write_rune(&sb, rune('A' + offset))
			for _ in 0 ..< n_minus_offset {
				strings.write_byte(&sb, ' ')
			}
		}
	}

	return strings.to_string(sb)
}
