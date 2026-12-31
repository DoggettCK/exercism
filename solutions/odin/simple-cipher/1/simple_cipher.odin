package simple_cipher

import "core:strings"
import "core:unicode"
import "core:math/rand"

RANDOM_KEY_LEN :: 128
OFFSET_ENCODE :: 1
OFFSET_DECODE :: -1

decode :: proc(ciphertext, key: string) -> string {
	if !validate_key(key) {
			return ""
		}

		return shift(ciphertext, key, OFFSET_DECODE)
}

encode :: proc(plaintext, key: string) -> string {
	if !validate_key(key) {
		return ""
	}

	return shift(plaintext, key, OFFSET_ENCODE)
}

key :: proc() -> string {
	random_key := strings.builder_make()

	for i in 0..<RANDOM_KEY_LEN {
		strings.write_rune(&random_key, 'a' + rune(rand.int_max(26)))
	}

	return strings.to_string(random_key)
}

@(private = "file")
validate_key :: proc(key: string) -> bool {
	if len(key) == 0 {
		return false
	}

	for r in key {
		if unicode.is_upper(r) {
			return false;
		}
	}

	return true
}


@(private = "file")
shift :: proc(s, key: string, offset_dir: int) -> string {
	out := make([]byte, len(s))
	i := 0
	k := 0

	for r in s {
		kb := key[k]

		offset := offset_dir * int(kb - 'a')
		out[i] = u8((int(r - 'a') + offset) %% 26 + 'a')

		i += 1
		k = (k + 1) %% len(key)
	}

	return string(out)
}
