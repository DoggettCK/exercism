package sublist

Comparison :: enum {
	Equal,
	Sublist,
	Superlist,
	Unequal,
}

@(private = "file")
contains :: proc(haystack: []$T, needle: []T) -> bool {
	if len(needle) == 0 {
		return true
	}

	if len(needle) > len(haystack) {
		return false
	}

	for i in 0 ..= (len(haystack) - len(needle)) {
		all_in_haystack := true

		for j in i ..< (i + len(needle)) {
			all_in_haystack &= haystack[j] == needle[j - i]
		}

		if all_in_haystack {
			return true
		}
	}

	return false
}

compare :: proc(list_a: []$T, list_b: []T) -> Comparison {
	if len(list_a) == len(list_b) {
		if contains(list_a, list_b) {
			return .Equal
		} else {
			return .Unequal
		}
	}

	if len(list_a) < len(list_b) {
		if contains(list_b, list_a) {
			return .Sublist
		} else {
			return .Unequal
		}
	}

	if contains(list_a, list_b) {
		return .Superlist
	} else {
		return .Unequal
	}
}
