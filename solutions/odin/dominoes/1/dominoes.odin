package dominoes

Pair :: struct($A, $B: typeid) {
	first:  A,
	second: B,
}

Domino :: Pair(u8, u8)

chain :: proc(dominoes: []Domino) -> ([]Domino, bool) {
	l := len(dominoes)
	if l == 0 {
		return []Domino{}, true
	}

	used := make([]bool, l, allocator = context.temp_allocator)
	path: [dynamic]Domino

	append(&path, dominoes[0])
	used[0] = true

	found := extend(dominoes, &used, &path)

	return path[:], found
}

extend :: proc(dominoes: []Domino, used: ^[]bool, path: ^[dynamic]Domino) -> bool {
	open_end := path[len(path) - 1].second

	if len(path) == len(dominoes) {
		// Every domino placed, does the loop close?
		return path[0].first == open_end
	}

	for domino, i in dominoes {
		if used[i] {
			continue
		}

		if domino.first != open_end && domino.second != open_end {
			continue
		}

		oriented := domino

		if domino.first != open_end {
			oriented = flip(domino)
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
