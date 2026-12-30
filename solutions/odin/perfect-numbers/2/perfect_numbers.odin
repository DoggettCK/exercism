package perfect_numbers

Classification :: enum {
	Perfect,
	Abundant,
	Deficient,
	Undefined,
}

@(private = "file")
aliquot_sum :: proc(number: uint) -> uint {
	if number == 1 {
		return 0
	}

	sum: uint = 0

	for d := uint(1); d * d <= number; d += 1 {
		if number % d == 0 {
			sum += d
			pair: uint = number / d

			if pair != number && pair != d {
				sum += pair
			}
		}
	}

	return sum
}

classify :: proc(number: uint) -> Classification {
	if number == 0 {
		return .Undefined
	}

	aliquot := aliquot_sum(number)

	if aliquot == number {
		return .Perfect
	}

	return aliquot < number ? .Deficient : .Abundant
}
