package book_store

GROUP_COSTS := [6]u32{0, 800, 1520, 2160, 2560, 3000}
FIVE_THREE_SAVINGS: u32 = GROUP_COSTS[5] + GROUP_COSTS[3] - 2 * GROUP_COSTS[4]

total :: proc(books: []u32) -> u32 {
	counts := make(map[u32]u32)
	defer delete(counts)

	for book in books {
		counts[book] += 1
	}

	groups_of: [6]u32

	for {
		if len(counts) == 0 {
			break
		}

		groups_of[len(counts)] += 1
		counts_to_remove: [dynamic]u32

		for k, _ in counts {
			counts[k] -= 1
			if counts[k] <= 0 {
				append(&counts_to_remove, k)
			}
		}

		for k in counts_to_remove {
			delete_key(&counts, k)
		}

		delete(counts_to_remove)
	}

	swaps := min(groups_of[5], groups_of[3])

	total: u32 = 0

	for g, i in groups_of {
		total += g * GROUP_COSTS[i]
	}

	return total - swaps * FIVE_THREE_SAVINGS
}
