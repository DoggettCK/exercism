package sublist

import "core:slice"

Comparison :: enum {
	Equal,
	Sublist,
	Superlist,
	Unequal,
}

@(private = "file")
contains :: proc(haystack: []$T, needle: []T) -> bool {
	for i in 0 ..= (len(haystack) - len(needle)) {
		if slice.equal(haystack[i:][:len(needle)], needle) {
			return true
		}
	}

	return false
}

compare :: proc(list_a: []$T, list_b: []T) -> Comparison {
	switch {
	case len(list_a) == len(list_b):
		if slice.equal(list_a, list_b) {
			return .Equal
		}
	case len(list_a) < len(list_b):
		if contains(list_b, list_a) {
			return .Sublist
		}
	case:
		if contains(list_a, list_b) {
			return .Superlist
		}
	}

	return .Unequal

}
