package dominoes

Pair :: struct($A, $B: typeid) {
	first:  A,
	second: B,
}

Domino :: Pair(u8, u8)

chain :: proc(dominoes: []Domino, allocator := context.allocator) -> ([]Domino, bool) {
	if len(dominoes) == 0 {
		return nil, true
	}

	used := make([]bool, len(dominoes), allocator = context.temp_allocator)
	path := make([dynamic]Domino, 0, len(dominoes))

	append(&path, dominoes[0])
	used[0] = true

	if !extend(dominoes, used, &path) {
		delete(path)

		return nil, false
	}

	return path[:], true
}

@(private = "file")
extend :: proc(dominoes: []Domino, used: []bool, path: ^[dynamic]Domino) -> bool {
	open_end := path[len(path) - 1].second

	if len(path) == len(dominoes) {
		// Every domino placed, does the loop close?
		return path[0].first == open_end
	}

	for domino, i in dominoes {
		if used[i] {
			continue
		}

		oriented: Domino

		switch open_end {
		case domino.first:
			oriented = domino
		case domino.second:
			oriented = flip(domino)
		case:
			continue
		}

		used[i] = true
		append(path, oriented)

		if extend(dominoes, used, path) {
			return true
		}

		// backtrack
		pop(path)
		used[i] = false
	}

	return false
}

@(private = "file")
flip :: proc(domino: Domino) -> Domino {
	return {domino.second, domino.first}
}
