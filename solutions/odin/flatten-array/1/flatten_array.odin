package flatten_array

Item :: union {
	i32,
	[]Item,
}

flatten :: proc(input: Item) -> []i32 {
	out: [dynamic]i32

	flatten_items(input, &out)

	return out[:]
}

@(private = "file")
flatten_items :: proc(input: Item, out: ^[dynamic]i32) {
	if input == nil {
		return
	}

	switch value in input {
	case i32:
		append(out, value)
	case []Item:
		for item in value {
			flatten_items(item, out)
		}
	}
}
