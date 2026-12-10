package armstrong_numbers

ipow :: proc(base: u128, exp: int) -> u128 {
	result: u128 = 1

	for _ in 0 ..< exp {
		result *= base
	}

	return result
}

is_armstrong_number :: proc(n: u128) -> bool {
	exp := 0
	for num := n; num > 0; num /= 10 {
		exp += 1
	}

	sum: u128 = 0
	for num := n; num > 0; num /= 10 {
		sum += ipow(num % 10, exp)
	}

	return sum == n
}
