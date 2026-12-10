package isbn_verifier

import "core:strings"

is_valid :: proc(isbn: string) -> bool {
	reversed := strings.reverse(isbn)
	digits: [dynamic]int
	defer {
		delete(reversed)
		delete(digits)
	}

	i := 0

	for r in reversed {
		if r == '-' {
			continue
		}

		if i == 0 && r == 'X' {
			i += 1
			append(&digits, 10)
			continue
		}

		if r >= '0' && r <= '9' {
			i += 1
			append(&digits, int(r - '0'))
			continue
		}
		return false
	}

	if len(digits) != 10 {return false}

	checksum := 0

	for d, i in digits {
		checksum += d * (i + 1)
	}

	return checksum % 11 == 0
}
