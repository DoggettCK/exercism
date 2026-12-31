package knapsack

Item :: struct {
	weight: u32,
	value:  u32,
}

maximum_value :: proc(maximum_weight: u32, items: []Item) -> u32 {
	best := make([]u32, maximum_weight + 1)
	defer delete(best)

	for item in items {
		for end := maximum_weight + 1; end > item.weight; end -= 1 {
			w := end - 1
			skip := best[w]
			take := best[w - item.weight] + item.value
			best[w] = max(skip, take)
		}
	}

	return best[maximum_weight]
}
