package circular_buffer

// Complete the Buffer data structure.
Buffer :: struct {
	read_index: int,
	count:      int,
	values:     []int,
}

Error :: enum {
	None,
	BufferEmpty,
	BufferFull,
}

new_buffer :: proc(capacity: int) -> Buffer {
	assert(capacity > 0)
	return Buffer{values = make([]int, capacity)}
}

destroy_buffer :: proc(b: ^Buffer) {
	delete(b.values)
}

clear :: proc(b: ^Buffer) {
	b.read_index = 0
	b.count = 0
}

read :: proc(b: ^Buffer) -> (out: int, err: Error) {
	if b.count == 0 {
		err = .BufferEmpty
		return
	}

	out = b.values[b.read_index]
	b.read_index = (b.read_index + 1) % len(b.values)
	b.count -= 1

	return
}

write :: proc(b: ^Buffer, value: int) -> Error {
	if b.count == len(b.values) {
		return .BufferFull
	}

	write_index := (b.read_index + b.count) % len(b.values)

	b.values[write_index] = value
	b.count += 1

	return .None
}

overwrite :: proc(b: ^Buffer, value: int) {
	if b.count == len(b.values) {
		_, _ = read(b)
	}

	_ = write(b, value)
}
