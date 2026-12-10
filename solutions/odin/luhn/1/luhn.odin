package luhn

valid :: proc(value: string) -> bool {
	sum := 0
	digits_count := 0

	#reverse for r, i in value {
		if r == ' ' {
			continue
		}

		if r < '0' || r > '9' {
			return false
		}

		digit := int(r - '0')

		if digits_count % 2 == 1 {
			digit *= 2
			if digit > 9 {
				digit -= 9
			}
		}

		sum += digit
		digits_count += 1
	}

	return digits_count > 1 && sum % 10 == 0
}
