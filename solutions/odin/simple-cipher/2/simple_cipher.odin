package simple_cipher

import "core:strings"
import "core:math/rand"

RANDOM_KEY_LEN :: 128
ENCODE :: 1
DECODE :: -1

decode :: proc(ciphertext, key: string) -> string {
	if !validate_key(key) {
			return ""
		}

		return shift(ciphertext, key, DECODE)
}

encode :: proc(plaintext, key: string) -> string {
	if !validate_key(key) {
		return ""
	}

	return shift(plaintext, key, ENCODE)
}

key :: proc() -> string {
	random_key := strings.builder_make()

	for _ in 0..<RANDOM_KEY_LEN {
		strings.write_byte(&random_key, 'a' + byte(rand.int_max(26)))
	}

	return strings.to_string(random_key)
}

@(private = "file")
validate_key :: proc(key: string) -> bool {
	if len(key) == 0 {
		return false
	}

	for r in key {
		if r < 'a' || r > 'z' {
			return false;
		}
	}

	return true
}


@(private = "file")
shift :: proc(s, key: string, dir: int) -> string {
	out := make([]byte, len(s))

	for r, i in s {
		amount := dir * int(key[i %% len(key)] -'a')
		out[i] = u8((int(r - 'a') + amount) %% 26 + 'a')
	}

	return string(out)
}
