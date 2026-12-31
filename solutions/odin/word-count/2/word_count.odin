package word_count

import "core:strings"
import "core:unicode"

count_word :: proc(input: string) -> map[string]u32 {
	out := make(map[string]u32)
	word := strings.builder_make(context.temp_allocator)

	flush :: proc(out: ^map[string]u32, word: ^strings.Builder) {
		defer strings.builder_reset(word)

		trimmed := strings.trim(strings.to_string(word^), "'")

		if trimmed == "" {
			return
		}

		key, count, just_inserted, _ := map_entry(out, trimmed)
		if just_inserted {
			key^ = strings.clone(trimmed)
		}
		count^ += 1
	}

	for r in input {
		if is_alnum_or_quote(r) {
			strings.write_rune(&word, unicode.to_lower(r))
		} else {
			flush(&out, &word)
		}
	}

	flush(&out, &word)

	return out
}

@(private = "file")
is_alnum_or_quote :: proc(r: rune) -> bool {
	return unicode.is_alpha(r) || unicode.is_number(r) || r == '\''
}
