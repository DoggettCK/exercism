package word_count

import "core:strings"
import "core:unicode"

count_word :: proc(input: string) -> map[string]u32 {
	out := make(map[string]u32)
	word := strings.builder_make(context.temp_allocator)

	flush := proc(out: ^map[string]u32, word: ^strings.Builder) {
		trimmed := trim_quotes(strings.to_string(word^))

		if len(trimmed) != 0 {
			key_ptr, wc, just_inserted, _ := map_entry(out, trimmed)
			if just_inserted {
				key_ptr^ = strings.clone(trimmed)
			}
			wc^ += 1
		}

		strings.builder_reset(word)
	}

	for r, i in input {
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
	switch {
	case unicode.is_alpha(r):
		return true
	case unicode.is_number(r):
		return true
	case r == '\'':
		return true
	case:
		return false
	}
}

@(private = "file")
trim_quotes :: proc(str: string) -> string {
	first_non_quote, last_non_quote := -1, len(str)

	for r, i in str {
		if r != '\'' {
			first_non_quote = i
			break
		}
	}

	if first_non_quote < 0 {
		return ""
	}

	#reverse for r, i in str {
		if r != '\'' {
			last_non_quote = i
			break
		}
	}

	return str[first_non_quote:][:last_non_quote - first_non_quote + 1]
}
