package isbn_verifier

import "core:strings"

is_valid :: proc(isbn: string) -> bool {
	count, sum := 0, 0

	for r in isbn {
		value: int
		switch r {
		case '-':
			continue
		case '0' ..= '9':
			value = int(r - '0')
		case 'X':
			if count != 9 {return false}
			value = 10
		case:
			return false
		}

		sum += value * (10 - count)
		count += 1
	}

	return count == 10 && sum % 11 == 0
}
