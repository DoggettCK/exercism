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
	names:       map[string]int, // maps name to definition ID of latest definition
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
}

// Evaluates fires a Forth VM and feeds it the user input lines.
// It return the state of the Forth VM stack and an error if one occurs.
evaluate :: proc(input: ..string) -> (output: []int, error: Error) {
	vm := Forth {
		definitions = make([dynamic][dynamic]Instruction, context.temp_allocator),
		names       = make(map[string]int, context.temp_allocator),
	}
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

	body := make([dynamic]Instruction, context.temp_allocator)

	for token in strings.fields_iterator(rest) {
		if token == ";" {
			idx := len(vm.definitions)
			append(&vm.definitions, body)
			vm.names[strings.clone(name, context.temp_allocator)] = idx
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
	if id, found := vm.names[token]; found {
		return Call(id), .None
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
stack_pop_2 :: proc(vm: ^Forth) -> (a, b: int, err: Error) {
	b = stack_pop(vm) or_return
	a = stack_pop(vm) or_return

	return
}

@(private = "file")
stack_pop :: proc(vm: ^Forth) -> (val: int, err: Error) {
	value, ok := pop_safe(&vm.stack)

	if !ok {
		return 0, .Stack_Underflow
	}

	return value, .None
}

@(private = "file")
execute :: proc(vm: ^Forth, instruction: Instruction) -> Error {
	switch v in instruction {
	case Push:
		append(&vm.stack, int(v))
	case Call:
		for step in vm.definitions[int(v)] {
			execute(vm, step) or_return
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
