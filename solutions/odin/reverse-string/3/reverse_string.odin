package reverse_string

import "core:strings"
import "core:unicode/utf8"

reverse :: proc(str: string, allocator := context.allocator) -> string {
	sb := strings.builder_make(0, len(str), allocator)
	graphemes, _, _, _ := utf8.decode_grapheme_clusters(str, allocator = context.temp_allocator)

	cluster_end := len(str)

	#reverse for g in graphemes {
		strings.write_string(&sb, str[g.byte_index:cluster_end])
		cluster_end = g.byte_index
	}

	return strings.to_string(sb)
}
