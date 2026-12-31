package robotname

import "core:container/bit_array"
import "core:math/rand"
import "core:strconv"

MAX_ROBOTS :: 26 * 26 * 10 * 10 * 10

@(private = "file")
encode :: proc(number: u32, buf: ^[5]u8) {
	n := number
	digits := n % 1000
	n /= 1000
	letter2 := n % 26
	letter1 := n / 26

	buf[0] = u8(letter1 + 'A')
	buf[1] = u8(letter2 + 'A')
	buf[2] = u8((digits / 100) + '0')
	buf[3] = u8((digits % 100) / 10 + '0')
	buf[4] = u8((digits % 10) + '0')
}

@(private = "file")
decode :: proc(name: string) -> u32 {
	n := u32((name[0] - 'A')) * 26
	n += u32(name[1] - 'A')
	n *= 1000

	digits, _ := strconv.parse_uint(name[2:5], 10)

	n += u32(digits)

	return n
}

Robot_Storage :: struct {
	used:       bit_array.Bit_Array,
	used_count: u32,
	names:      [][5]u8,
}

Robot :: struct {
	id:   u32,
	name: string,
}

Error :: enum {
	None,
	Could_Not_Create_Name,
}

make_storage :: proc() -> Robot_Storage {
	storage := Robot_Storage{}
	ok := bit_array.init(&storage.used, MAX_ROBOTS)
	storage.names = make([][5]u8, MAX_ROBOTS)

	assert(ok, "couldn't init robot name storage")

	return storage
}

delete_storage :: proc(storage: ^Robot_Storage) {
	delete(storage.names)
	bit_array.destroy(&storage.used)
}

new_robot :: proc(storage: ^Robot_Storage) -> (Robot, Error) {
	id, err := new_name(storage)

	if err != .None {
		return Robot{}, err
	}

	encode(id, &storage.names[id])

	return Robot{id, string(storage.names[id][:])}, .None
}

reset :: proc(storage: ^Robot_Storage, r: ^Robot) -> Error {
	id, err := new_name(storage)

	if err != .None {
		return err
	}

	bit_array.unset(&storage.used, r.id)
	storage.used_count -= 1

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

	for true {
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
