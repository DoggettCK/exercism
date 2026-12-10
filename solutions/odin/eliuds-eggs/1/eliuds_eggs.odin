package eliuds_eggs

BITS_SET := [16]uint{0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4}

egg_count :: proc(number: uint) -> uint {
	n := number
	count: uint

	for n > 0 {
		count += BITS_SET[n & 0xF]
		n >>= 4
	}

	return count
}
