package pascals_triangle

rows :: proc(count: int) -> [][]u128 {
	out := make([][]u128, count)

	for i in 0 ..< count {
		row := make([]u128, i + 1)

		row[0] = 1
		row[i] = 1

		for j in 1 ..< i {
			prev := out[i - 1]
			row[j] = prev[j - 1] + prev[j]
		}

		out[i] = row
	}

	return out
}
