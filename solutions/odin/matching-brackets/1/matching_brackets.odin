package matching_brackets

@(private = "file")
closer_for :: proc(r: rune) -> rune {
	switch r {
	case '(':
		return ')'
	case '[':
		return ']'
	case '{':
		return '}'
	case:
		return 0

	}
}

@(private = "file")
is_closer :: proc(r: rune) -> bool {
	switch r {
	case ')', ']', '}':
		return true
	case:
		return false

	}

}

is_balanced :: proc(input: string) -> bool {
	stack: [dynamic]rune
	defer delete(stack)

	depth := 0
	valid := true

	for r in input {
		if !valid {
			break
		}

		closer := closer_for(r)

		if closer != 0 {
			append(&stack, closer)
			depth += 1
			continue
		}

		if is_closer(r) {
			value, ok := pop_safe(&stack)

			if !ok {
				return false
			}

			valid = depth > 0 && value == r
			depth -= 1
		}
	}

	return valid && depth == 0
}
