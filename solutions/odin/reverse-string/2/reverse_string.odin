package reverse_string

import "core:strings"
import "core:unicode/utf8"

reverse :: proc(str: string, allocator := context.allocator) -> string {
	sb := strings.builder_make(0, len(str), allocator)
	graphemes, _, _, _ := utf8.decode_grapheme_clusters(str, allocator = context.temp_allocator)

	#reverse for g in graphemes {
		strings.write_string(&sb, g.text)
	}

	return strings.to_string(sb)
}
