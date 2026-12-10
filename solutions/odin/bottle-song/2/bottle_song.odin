package bottle_song

import "core:fmt"
import "core:strings"

@(rodata)
number_words := [?]string {
	"No",
	"One",
	"Two",
	"Three",
	"Four",
	"Five",
	"Six",
	"Seven",
	"Eight",
	"Nine",
	"Ten",
}

@(rodata)
number_words_lower := [?]string {
	"no",
	"one",
	"two",
	"three",
	"four",
	"five",
	"six",
	"seven",
	"eight",
	"nine",
	"ten",
}

recite :: proc(start_bottles, take_down: int) -> []string {
	output: [dynamic]string

	for i in 0 ..< take_down {
		n := start_bottles - i

		if i > 0 {
			append(&output, strings.clone(""))
		}

		append_verse(&output, n)
	}

	return output[:]
}

append_verse :: proc(out: ^[dynamic]string, n: int) {
	first_line := fmt.aprintf("%s green bottle%s hanging on the wall,", number_words[n], plural(n))

	append(out, first_line)
	append(out, strings.clone(first_line))
	append(out, strings.clone("And if one green bottle should accidentally fall,"))
	append(
		out,
		fmt.aprintf(
			"There'll be %s green bottle%s hanging on the wall.",
			number_words_lower[n - 1],
			plural(n - 1),
		),
	)
}

plural :: proc(n: int) -> string {
	return n == 1 ? "" : "s"
}
