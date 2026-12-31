package robotname

import "core:container/bit_array"
import "core:math/rand"

NAME_LEN :: 5
LETTERS :: 26
DIGIT_COMBOS :: 1000
MAX_ROBOTS :: LETTERS * LETTERS * DIGIT_COMBOS

@(private = "file")
encode :: proc(number: u32, buf: ^[NAME_LEN]u8) {
	n := number
	digits := n % DIGIT_COMBOS
	n /= DIGIT_COMBOS
	letter2 := n % LETTERS
	letter1 := n / LETTERS

	buf[0] = u8(letter1 + 'A')
	buf[1] = u8(letter2 + 'A')
	buf[2] = u8((digits / 100) + '0')
	buf[3] = u8((digits % 100) / 10 + '0')
	buf[4] = u8((digits % 10) + '0')
}

Robot_Storage :: struct {
	used:       bit_array.Bit_Array,
	used_count: u32,
	names:      [][NAME_LEN]u8,
}

Robot :: struct {
	id:   Maybe(u32),
	name: string,
}

Error :: enum {
	None,
	Could_Not_Create_Name,
}

make_storage :: proc() -> Robot_Storage {
	storage := Robot_Storage{}
	ok := bit_array.init(&storage.used, MAX_ROBOTS)

	assert(ok, "couldn't init robot name storage")

	storage.names = make([][NAME_LEN]u8, MAX_ROBOTS)

	return storage
}

delete_storage :: proc(storage: ^Robot_Storage) {
	delete(storage.names)
	bit_array.destroy(&storage.used)
}

new_robot :: proc(storage: ^Robot_Storage) -> (Robot, Error) {
	robot := Robot{}

	err := reset(storage, &robot)

	return robot, err
}

reset :: proc(storage: ^Robot_Storage, r: ^Robot) -> Error {
	id := new_name(storage) or_return

	if old, ok := r.id.?; ok {
		bit_array.unset(&storage.used, old)
		storage.used_count -= 1
	}

	encode(id, &storage.names[id])

	r.id = id
	r.name = string(storage.names[id][:])

	return .None
}

@(private = "file")
new_name :: proc(storage: ^Robot_Storage) -> (u32, Error) {
	if storage.used_count == MAX_ROBOTS {
		return 0, .Could_Not_Create_Name
	}

	n: u32

	for {
		n = rand.uint32_max(MAX_ROBOTS)
		used, ok := bit_array.get(&storage.used, n)

		assert(ok, "invalid index into robot name storage")

		if !used {
			break
		}
	}

	bit_array.set(&storage.used, n)
	storage.used_count += 1

	return n, .None
}
