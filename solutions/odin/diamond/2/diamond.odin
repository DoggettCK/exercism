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

		letter_idx := n - abs(n - i)
		padding := n - letter_idx
		current_letter := 'A' + rune(letter_idx)

		write_spaces(&sb, padding)
		strings.write_rune(&sb, current_letter)

		if letter_idx > 0 {
			write_spaces(&sb, 2 * letter_idx - 1)
			strings.write_rune(&sb, current_letter)
		}

		write_spaces(&sb, padding)
	}

	return strings.to_string(sb)
}

@(private = "file")
write_spaces :: proc(sb: ^strings.Builder, n: int) {
	for _ in 0 ..< n {
		strings.write_byte(sb, ' ')
	}
}
