package food_chain

import "core:fmt"
import "core:strings"

Verse :: struct {
	name:     string,
	reaction: string,
	suffix:   string,
}

VERSES := [?]Verse {
	{"fly", "", ""},
	{
		"spider",
		"It wriggled and jiggled and tickled inside her.",
		" that wriggled and jiggled and tickled inside her",
	},
	{"bird", "How absurd to swallow a bird!", ""},
	{"cat", "Imagine that, to swallow a cat!", ""},
	{"dog", "What a hog, to swallow a dog!", ""},
	{"goat", "Just opened her throat and swallowed a goat!", ""},
	{"cow", "I don't know how she swallowed a cow!", ""},
	{"horse", "She's dead, of course!", ""},
}

CLOSER :: "I don't know why she swallowed the fly. Perhaps she'll die."

recite :: proc(start, end: int) -> string {
	last_verse := len(VERSES)

	sb := strings.builder_make(context.temp_allocator)

	for v in start ..= end {
		idx := v - 1
		verse := VERSES[idx]

		fmt.sbprintf(&sb, "I know an old lady who swallowed a %s.\n", verse.name)

		if v == last_verse {
			fmt.sbprintf(&sb, "%s", verse.reaction)
		} else {
			if len(verse.reaction) != 0 {
				fmt.sbprintf(&sb, "%s\n", verse.reaction)
			}

			for j := idx; j > 0; j -= 1 {
				fmt.sbprintf(
					&sb,
					"She swallowed the %s to catch the %s%s.\n",
					VERSES[j].name,
					VERSES[j - 1].name,
					VERSES[j - 1].suffix,
				)
			}

			strings.write_string(&sb, CLOSER)
		}

		if v != end {
			strings.write_string(&sb, "\n\n")
		}
	}

	return strings.clone(strings.to_string(sb))

}
