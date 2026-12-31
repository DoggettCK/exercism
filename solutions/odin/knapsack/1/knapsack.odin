package knapsack

Item :: struct {
	weight: u32,
	value:  u32,
}

maximum_value :: proc(maximum_weight: u32, items: []Item) -> u32 {
	rows := len(items) + 1
	cols := maximum_weight + 1

	grid := make([][]u32, rows)

	for &row in grid {
		row = make([]u32, cols)
	}

	defer {
		for row in grid {
			delete(row)
		}
		delete(grid)
	}

	for i in 1 ..< rows {
		item := items[i - 1]
		for w in 0 ..< cols {
			grid[i][w] = grid[i - 1][w]
			if item.weight <= w {
				grid[i][w] = max(grid[i][w], grid[i - 1][w - item.weight] + item.value)
			}
		}
	}

	return grid[rows - 1][cols - 1]
}
