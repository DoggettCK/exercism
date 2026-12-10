package luhn

valid :: proc(value: string) -> bool {
	sum := 0
	digits_count := 0

	#reverse for r in value {
		switch r {
		case ' ':
			continue

		case '0' ..= '9':
			digit := int(r - '0')

			if digits_count % 2 == 1 {
				digit = double_digit(digit)
			}

			sum += digit
			digits_count += 1

		case:
			return false
		}
	}

	// Single digits are invalid per spec
	return digits_count > 1 && sum % 10 == 0
}

@(private = "file")
double_digit :: proc(d: int) -> int {
	digit := d * 2

	if digit > 9 {
		digit -= 9
	}

	return digit
}
