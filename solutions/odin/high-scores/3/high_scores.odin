package high_scores

import "core:slice"

TOP_N :: 3

High_Scores :: struct {
	values: []int,
}

new_scores :: proc(initial_values: []int) -> High_Scores {
	return High_Scores{slice.clone(initial_values)}
}

destroy_scores :: proc(s: ^High_Scores) {
	delete(s.values)
}

scores :: proc(s: High_Scores) -> []int {
	return slice.clone(s.values)
}

latest :: proc(s: High_Scores) -> int {
	return s.values[len(s.values) - 1]
}

personal_best :: proc(s: High_Scores) -> int {
	best, _ := slice.max(s.values)

	return best
}

personal_top_three :: proc(s: High_Scores) -> []int {
	sorted := scores(s)
	defer delete(sorted)
	slice.reverse_sort(sorted)

	top := make([]int, min(TOP_N, len(sorted)))

	copy(top, sorted)

	return top
}
