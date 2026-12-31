package matching_brackets

is_balanced :: proc(input: string) -> bool {
	stack: [dynamic]rune
	defer delete(stack)

	valid := true

	for r in input {
		switch r {
		case '(':
			append(&stack, ')')
		case '[':
			append(&stack, ']')
		case '{':
			append(&stack, '}')
		case ')', ']', '}':
			value, ok := pop_safe(&stack)
			if !ok || value != r {
				return false
			}

		}
	}

	return len(stack) == 0
}
