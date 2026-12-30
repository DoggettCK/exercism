package circular_buffer

// Complete the Buffer data structure.
Buffer :: struct {
	capacity:   int,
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
	return Buffer{capacity = capacity, values = make([]int, capacity)}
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
	b.read_index += 1
	b.read_index %= b.capacity
	b.count -= 1

	return
}

write :: proc(b: ^Buffer, value: int) -> Error {
	if b.count == b.capacity {
		return .BufferFull
	}

	write_index := (b.read_index + b.count) % b.capacity

	b.values[write_index] = value
	b.count += 1

	return .None
}

overwrite :: proc(b: ^Buffer, value: int) {
	if b.count == b.capacity {
		read(b)
	}

	write(b, value)
}
