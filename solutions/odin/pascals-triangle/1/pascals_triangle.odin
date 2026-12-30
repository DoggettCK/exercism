package pascals_triangle

rows :: proc(count: int) -> [][]u128 {
	size := count > 0 ? count : 1

	out := make([][]u128, count, allocator = context.allocator)

	for i in 0 ..< count {
		out[i] = make([]u128, i + 1, allocator = context.allocator)

		out[i][0] = 1
		out[i][i] = 1

		for j := 1; j < i; j += 1 {
			out[i][j] = out[i - 1][j - 1] + out[i - 1][j]
		}

	}

	return out
}
