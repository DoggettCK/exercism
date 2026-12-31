package two_bucket

State :: struct {
	start: int,
	other: int,
	moves: int,
}

Result :: struct {
	moves:        int,
	goal_bucket:  string,
	other_bucket: int,
}

BUCKET_ID_1 :: "one"
BUCKET_ID_2 :: "two"

measure :: proc(
	bucket_one: int,
	bucket_two: int,
	goal: int,
	start_bucket: string,
) -> (
	Result,
	bool,
) {
	starts_with_1 := start_bucket == BUCKET_ID_1
	other_bucket := starts_with_1 ? BUCKET_ID_2 : BUCKET_ID_1
	start_capacity := starts_with_1 ? bucket_one : bucket_two
	other_capacity := starts_with_1 ? bucket_two : bucket_one

	context.allocator = context.temp_allocator

	rows := start_capacity + 1
	cols := other_capacity + 1

	visited := make([]bool, rows * cols)
	defer delete(visited)

	queue: [dynamic]State
	head := 0

	// Rule: never end with the start bucket empty and the other bucket full.
	visited[0 * cols + other_capacity] = true
	visited[start_capacity * cols + 0] = true

	append(&queue, State{start_capacity, 0, 1})

	for head < len(queue) {
		s := queue[head]
		head += 1

		if s.start == goal {
			return success(s.moves, start_bucket, s.other), true
		}

		if s.other == goal {
			return success(s.moves, other_bucket, s.start), true
		}

		to_other := min(other_capacity - s.other, s.start)
		to_start := min(start_capacity - s.start, s.other)
		moves := s.moves + 1

		next_states := [6]State {
			{0, s.other, moves}, // empty start
			{s.start, 0, moves}, // empty other
			{start_capacity, s.other, moves}, // fill start
			{s.start, other_capacity, moves}, // fill other
			{s.start - to_other, s.other + to_other, moves}, // pour start to other
			{s.start + to_start, s.other - to_start, moves}, // pour other to start
		}

		for n in next_states {
			if visited[n.start * cols + n.other] {
				continue
			}

			visited[n.start * cols + n.other] = true
			append(&queue, n)
		}
	}

	return {}, false
}

@(private = "file")
success :: proc(moves: int, goal_bucket: string, other_bucket_liters: int) -> Result {
	return {moves, goal_bucket, other_bucket_liters}
}
