package bottle_song

import "core:fmt"
import "core:strings"


recite :: proc(start_bottles, take_down: int) -> []string {
	number_words := [11]string {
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

	output: [dynamic]string

	for n := start_bottles; n > start_bottles - take_down; n -= 1 {
		number_word := number_words[n]
		next_number_word := strings.to_lower(number_words[n - 1])
		defer delete(next_number_word)

		plural := n == 1 ? "" : "s"
		next_plural := n == 2 ? "" : "s"

		if (n != start_bottles) {
			append(&output, strings.clone(""))
		}

		append(&output, fmt.aprintf("%s green bottle%s hanging on the wall,", number_word, plural))
		append(&output, fmt.aprintf("%s green bottle%s hanging on the wall,", number_word, plural))
		append(&output, strings.clone("And if one green bottle should accidentally fall,"))
		append(
			&output,
			fmt.aprintf(
				"There'll be %s green bottle%s hanging on the wall.",
				next_number_word,
				next_plural,
			),
		)
	}

	return output[:]
}
