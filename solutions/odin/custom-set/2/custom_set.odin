package custom_set

import "core:slice"
import "core:strings"

Set :: map[int]struct{}

new_set :: proc(elements: ..int) -> Set {
	set := make(Set)

	for e in elements {
		add(&set, e)
	}

	return set
}

destroy_set :: proc(s: ^Set) {
	delete(s^)
}

to_string :: proc(s: Set) -> string {
	keys, _ := slice.map_keys(s, context.temp_allocator)
	slice.sort(keys)

	sb := strings.builder_make(context.temp_allocator)

	strings.write_byte(&sb, '[')

	for n, i in keys {
		if i > 0 {strings.write_string(&sb, ", ")}
		strings.write_int(&sb, n)
	}

	strings.write_byte(&sb, ']')

	return strings.clone(strings.to_string(sb))
}

is_empty :: proc(s: Set) -> bool {
	return len(s) == 0
}

contains :: proc(s: Set, element: int) -> bool {
	return element in s
}

is_subset :: proc(s: Set, other: Set) -> bool {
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
	return is_subset(s, other) && is_subset(other, s)
}

add :: proc(s: ^Set, elements: ..int) {
	for e in elements {
		s[e] = {}
	}
}

intersection :: proc(s: Set, other: Set) -> Set {
	set := make(Set)

	for n in s {
		if contains(other, n) {
			add(&set, n)
		}
	}

	return set
}

difference :: proc(s: Set, other: Set) -> Set {
	set := make(Set)

	for n in s {
		if !contains(other, n) {
			add(&set, n)
		}
	}

	return set
}

join :: proc(s: Set, other: Set) -> Set {
	set := make(Set)

	for n in s {
		add(&set, n)
	}
	for n in other {
		add(&set, n)
	}

	return set
}
