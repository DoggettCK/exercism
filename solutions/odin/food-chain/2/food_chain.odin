package food_chain

import "core:fmt"
import "core:strings"

Verse :: struct {
	name:     string,
	reaction: string,
	suffix:   string, // only set when this one being caught
}

WRIGGLE :: "wriggled and jiggled and tickled inside her"
CLOSER :: "I don't know why she swallowed the fly. Perhaps she'll die."

VERSES := [?]Verse {
	{"fly", "", ""},
	{"spider", "It " + WRIGGLE + ".", " that " + WRIGGLE},
	{"bird", "How absurd to swallow a bird!", ""},
	{"cat", "Imagine that, to swallow a cat!", ""},
	{"dog", "What a hog, to swallow a dog!", ""},
	{"goat", "Just opened her throat and swallowed a goat!", ""},
	{"cow", "I don't know how she swallowed a cow!", ""},
	{"horse", "She's dead, of course!", ""},
}

recite :: proc(start, end: int) -> string {
	sb := strings.builder_make()

	for verse_num in start ..= end {
		idx := verse_num - 1
		verse := VERSES[idx]
		is_last := verse_num == len(VERSES)

		fmt.sbprintfln(&sb, "I know an old lady who swallowed a %s.", verse.name)

		if verse.reaction != "" {
			fmt.sbprintfln(&sb, "%s", verse.reaction)
		}

		if !is_last {
			for j := idx; j > 0; j -= 1 {
				fmt.sbprintfln(
					&sb,
					"She swallowed the %s to catch the %s%s.",
					VERSES[j].name,
					VERSES[j - 1].name,
					VERSES[j - 1].suffix,
				)
			}

			fmt.sbprintln(&sb, CLOSER)
		}

		strings.write_byte(&sb, '\n')
	}

	return strings.trim_right(strings.to_string(sb), "\n")
}
