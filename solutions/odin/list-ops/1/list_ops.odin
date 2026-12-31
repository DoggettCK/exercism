package list_ops

// Returns a new list with 'other' appended to 'l'.
ls_append :: proc(l: []$T, other: []T) -> []T {
	return ls_concat([][]T{l, other})
}

// Creates a new list by concatenating all the argument lists.
ls_concat :: proc(lists: [][]$T) -> []T {
	length := 0

	for l in lists {
		length += len(l)
	}

	out := make([]T, length)

	idx := 0

	for l in lists {
		for i := 0; i < len(l); i += 1 {
			out[idx] = l[i]
			idx += 1
		}
	}

	return out
}

// Returns a list with only the elements for which the
// predicate 'pred' is true.
ls_filter :: proc(l: []$T, pred: proc(element: T) -> bool) -> []T {
	out: [dynamic]T

	for el in l {
		if pred(el) {
			append(&out, el)
		}
	}

	return out[:]
}

// Returns the length of the list.
ls_length :: proc(l: []$T) -> int {
	return len(l)
}

// Returns a list containing the result of calling 'transform'
// on each element of the list.
ls_map :: proc(l: []$T, transform: proc(element: T) -> $U) -> []U {
	out := make([]T, len(l))

	for el, i in l {
		out[i] = transform(el)
	}

	return out
}

// Returns the result of applying repeatively  'acc = fn(acc, e)' for each
// element e of the list (left-to-right), initializing 'acc' with 'initial_value'.
ls_foldl :: proc(l: []$T, initial_value: $U, fn: proc(acc: U, element: T) -> U) -> U {
	acc := initial_value

	for el in l {
		acc = fn(acc, el)
	}

	return acc
}

// Returns the result of applying repeatively  'acc = fn(acc, e)' for each
// element e of the list (right-to-left), initializing 'acc' with 'initial_value'.
ls_foldr :: proc(l: []$T, initial_value: $U, fn: proc(acc: U, element: T) -> U) -> U {
	acc := initial_value

	#reverse for el in l {
		acc = fn(acc, el)
	}

	return acc
}

// Returns a list with all the elements of the list in
// reverse order.
ls_reverse :: proc(l: []$T) -> []T {
	out := make([]T, len(l))

	idx := 0

	#reverse for el in l {
		out[idx] = el
		idx += 1
	}

	return out
}
