package custom_set

import "core:slice"
import "core:strings"

Set :: map[int]struct{}

new_set :: proc(elements: ..int) -> Set {
	set: Set

	for e in elements {
		add(&set, e)
	}

	return set
}

destroy_set :: proc(s: ^Set) {
	delete(s^)
}

to_string :: proc(s: Set) -> string {
	sb: strings.Builder
	strings.builder_init(&sb)
	started: bool
	keys, _err := slice.map_keys(s, context.temp_allocator)

	defer {
		strings.builder_destroy(&sb)
	}

	slice.sort(keys)

	strings.write_string(&sb, "[")

	for n, _ in keys {
		if started {strings.write_string(&sb, ", ")}
		started = true
		strings.write_int(&sb, n)
	}

	strings.write_string(&sb, "]")

	return strings.clone(strings.to_string(sb))
}

is_empty :: proc(s: Set) -> bool {
	return len(s) == 0
}

contains :: proc(s: Set, element: int) -> bool {
	return element in s
}

is_subset :: proc(s: Set, other: Set) -> bool {
	if !is_empty(s) && is_empty(other) {return false}

	for n in s {
		if !contains(other, n) {
			return false
		}
	}

	return true
}

is_disjoint :: proc(s: Set, other: Set) -> bool {
	for n in s {
		if contains(other, n) {
			return false
		}
	}

	return true
}

equal :: proc(s: Set, other: Set) -> bool {
	for n in s {
		if !contains(other, n) {
			return false
		}
	}
	for n in other {
		if !contains(s, n) {
			return false
		}
	}
	return true
}

add :: proc(s: ^Set, elements: ..int) {
	for e in elements {
		s[e] = {}
	}
}

intersection :: proc(s: Set, other: Set) -> Set {
	set: Set

	for n in s {
		if contains(other, n) {
			add(&set, n)
		}
	}

	return set
}

difference :: proc(s: Set, other: Set) -> Set {
	set: Set

	for n in s {
		if !contains(other, n) {
			add(&set, n)
		}
	}

	return set
}

join :: proc(s: Set, other: Set) -> Set {
	set: Set

	for n in s {
		add(&set, n)
	}
	for n in other {
		add(&set, n)
	}

	return set
}
