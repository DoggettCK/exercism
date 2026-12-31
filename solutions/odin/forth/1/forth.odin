package forth

import "core:strconv"
import "core:strings"

Push :: distinct int
Call :: distinct int
Op :: enum {
	Add,
	Sub,
	Mul,
	Div,
	Dup,
	Drop,
	Swap,
	Over,
}

Instruction :: union {
	Push,
	Call,
	Op,
}

Forth :: struct {
	stack:       [dynamic]int,
	definitions: [dynamic][dynamic]Instruction, // append-only, index == definition ID
	names:       map[string]int, // maps name to definition ID of latest definition}
}

// Set of Errors returned by `evaluate()`.
Error :: enum {
	None,
	Cant_Nest_Definitions,
	Cant_Redefine_Compilation_Word,
	Cant_Redefine_Number,
	Divide_By_Zero,
	Incomplete_Definition,
	Stack_Underflow,
	Unknown_Word,
	Unimplemented,
}

// Evaluates fires a Forth VM and feeds it the user input lines.
// It return the state of the Forth VM stack and an error if one occurs.
evaluate :: proc(input: ..string) -> (output: []int, error: Error) {
	vm := build_forth()
	defer if error != .None do delete(vm.stack)

	for line in input {
		lower := strings.to_lower(line, context.temp_allocator)

		for token in strings.fields_iterator(&lower) {
			switch token {
			case ":":
				define(&vm, &lower) or_return // consumes tokens up to ";"
			case:
				instruction := compile_token(&vm, token) or_return
				execute(&vm, instruction) or_return
			}
		}
	}

	return vm.stack[:], .None
}


@(private = "file")
build_forth :: proc() -> Forth {
	return {}
}

@(private = "file")
define :: proc(vm: ^Forth, rest: ^string) -> Error {
	name, ok := strings.fields_iterator(rest)

	if !ok {
		return .Incomplete_Definition
	}

	if _, is_number := strconv.parse_int(name, 10); is_number {
		return .Cant_Redefine_Number
	}

	if name == ":" || name == ";" {
		return .Cant_Redefine_Compilation_Word
	}

	context.allocator = context.temp_allocator

	body: [dynamic]Instruction

	for token in strings.fields_iterator(rest) {
		if token == ";" {
			idx := len(vm.definitions)
			append(&vm.definitions, body)
			vm.names[strings.clone(name)] = idx
			return .None
		}

		if token == ":" {
			return .Cant_Nest_Definitions
		}

		instruction := compile_token(vm, token) or_return

		append(&body, instruction)
	}

	return .Incomplete_Definition
}

@(private = "file")
compile_token :: proc(vm: ^Forth, token: string) -> (Instruction, Error) {
	// numbers compile to push operations
	if value, is_number := strconv.parse_int(token, 10); is_number {
		return Push(value), .None
	}
	// if the token is a user-defined word, compile to a call operation
	if token in vm.names {
		return Call(vm.names[token]), .None
	}

	// otherwise, it must be a built-in operator or unknown
	switch token {
	case "+":
		return Op.Add, .None
	case "-":
		return Op.Sub, .None
	case "*":
		return Op.Mul, .None
	case "/":
		return Op.Div, .None
	case "dup":
		return Op.Dup, .None
	case "drop":
		return Op.Drop, .None
	case "swap":
		return Op.Swap, .None
	case "over":
		return Op.Over, .None
	}

	return nil, .Unknown_Word
}

@(private = "file")
stack_pop_2 :: proc(vm: ^Forth) -> (a: int, b: int, err: Error) {
	b = stack_pop(vm) or_return
	a = stack_pop(vm) or_return

	return
}

@(private = "file")
stack_pop :: proc(vm: ^Forth) -> (val: int, err: Error) {
	if len(vm.stack) == 0 {
		return 0, .Stack_Underflow
	}

	a := pop(&vm.stack)

	return a, .None
}

@(private = "file")
execute :: proc(vm: ^Forth, instruction: Instruction) -> Error {
	switch v in instruction {
	case Push:
		append(&vm.stack, int(v))
	case Call:
		definition_id := int(v)
		for i in 0 ..< len(vm.definitions[definition_id]) {
			instruction := vm.definitions[definition_id][i]
			execute(vm, instruction) or_return
		}
	case Op:
		switch v {
		case .Add:
			a, b := stack_pop_2(vm) or_return
			append(&vm.stack, a + b)

		case .Sub:
			a, b := stack_pop_2(vm) or_return
			append(&vm.stack, a - b)

		case .Mul:
			a, b := stack_pop_2(vm) or_return
			append(&vm.stack, a * b)

		case .Div:
			a, b := stack_pop_2(vm) or_return
			if b == 0 {
				return .Divide_By_Zero
			}
			append(&vm.stack, a / b)

		case .Dup:
			a := stack_pop(vm) or_return
			append(&vm.stack, a, a)


		case .Drop:
			_ = stack_pop(vm) or_return

		case .Swap:
			a, b := stack_pop_2(vm) or_return
			append(&vm.stack, b, a)

		case .Over:
			a, b := stack_pop_2(vm) or_return
			append(&vm.stack, a, b, a)

		}
	}

	return .None
}
