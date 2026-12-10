package high_scores

import "core:sort"

TOP_N :: 3

// Complete the HighScores data structure.
High_Scores :: struct {
	values: []int,
	count:  int,
}

new_scores :: proc(initial_values: []int) -> High_Scores {
	count := len(initial_values)
	values := make([]int, count)
	copy(values, initial_values)

	return High_Scores{values = values, count = count}
}

destroy_scores :: proc(s: ^High_Scores) {
	delete(s.values)
}

scores :: proc(s: High_Scores) -> []int {
	copied := make([]int, len(s.values))

	copy(copied, s.values)

	return copied
}

latest :: proc(s: High_Scores) -> int {
	return s.values[s.count - 1]
}

personal_best :: proc(s: High_Scores) -> int {
	sorted := sorted_scores(s)
	defer delete(sorted)

	return sorted[0]
}

personal_top_three :: proc(s: High_Scores) -> []int {
	sorted := sorted_scores(s)
	defer delete(sorted)

	result := make([]int, min(TOP_N, s.count))

	for i := 0; i < TOP_N && i < s.count; i += 1 {
		result[i] = sorted[i]
	}

	return result
}

@(private = "file")
sorted_scores :: proc(s: High_Scores) -> []int {
	sorted := scores(s)
	sort.reverse_stable_sort(sort.slice_interface(&sorted))

	return sorted
}
