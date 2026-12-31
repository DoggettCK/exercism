package book_store

BOOK_COUNTS :: 5
@(rodata)
GROUP_COSTS := [BOOK_COUNTS + 1]u32{0, 800, 1520, 2160, 2560, 3000}
FIVE_THREE_SAVINGS: u32 = GROUP_COSTS[5] + GROUP_COSTS[3] - 2 * GROUP_COSTS[4]

total :: proc(books: []u32) -> u32 {
	counts: [BOOK_COUNTS + 1]u32

	for book in books {
		counts[book] += 1
	}

	groups_of: [BOOK_COUNTS + 1]u32

	for {
		biggest_group: u32

		for &c in counts {
			if c > 0 {
				c -= 1
				biggest_group += 1
			}
		}

		if biggest_group == 0 {
			break
		}

		groups_of[biggest_group] += 1
	}

	swaps := min(groups_of[5], groups_of[3])

	sum: u32

	for g, i in groups_of {
		sum += g * GROUP_COSTS[i]
	}

	return sum - swaps * FIVE_THREE_SAVINGS
}
