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

	sum: uint = 1

	for d: uint = 2; d * d <= number; d += 1 {
		if number % d != 0 {
			continue
		}

		sum += d
		pair: uint = number / d

		if pair == d {
			continue
		}

		sum += pair
	}

	return sum
}

classify :: proc(number: uint) -> Classification {
	if number < 1 {return .Undefined}

	aliquot := aliquot_sum(number)

	switch {
	case aliquot > number:
		return .Abundant
	case aliquot < number:
		return .Deficient
	case:
		return .Perfect
	}
}
