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

measure :: proc(bucket_one, bucket_two, goal: int, start_bucket: string) -> (Result, bool) {
	start_capacity, other_capacity := bucket_one, bucket_two
	other_bucket := BUCKET_ID_2

	if start_bucket == BUCKET_ID_2 {
		start_capacity, other_capacity = other_capacity, start_capacity
		other_bucket = BUCKET_ID_1
	}

	rows := start_capacity + 1
	cols := other_capacity + 1

	visited := make(map[[2]int]bool, context.temp_allocator)
	queue := make([dynamic]State, context.temp_allocator)

	// Rule: never end with the start bucket empty and the other bucket full.
	visited[{0, other_capacity}] = true

	// Add starting state
	visited[{start_capacity, 0}] = true

	append(&queue, State{start_capacity, 0, 1})

	for head := 0; head < len(queue); head += 1 {
		s := queue[head]

		if s.start == goal {
			return {s.moves, start_bucket, s.other}, true

		}

		if s.other == goal {
			return {s.moves, other_bucket, s.start}, true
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
			key := [2]int{n.start, n.other}

			if key not_in visited {
				visited[{n.start, n.other}] = true
				append(&queue, n)
			}
		}
	}

	return {}, false
}
