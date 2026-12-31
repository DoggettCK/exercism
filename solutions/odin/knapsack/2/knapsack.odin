package knapsack

Item :: struct {
	weight: u32,
	value:  u32,
}

maximum_value :: proc(maximum_weight: u32, items: []Item) -> u32 {
	rows := len(items) + 1
	cols := maximum_weight + 1

	grid := make([][]u32, rows)
	defer {
		delete(grid)
	}

	for &row in grid {
		row = make([]u32, cols)
	}

	defer {
		for row in grid {
			delete(row)
		}
	}

	for item, i in items {
		for w in 0 ..< cols {
			grid[i + 1][w] = grid[i][w]

			if item.weight <= w {
				grid[i + 1][w] = max(grid[i + 1][w], grid[i][w - item.weight] + item.value)
			}
		}
	}

	return grid[rows - 1][cols - 1]
}
