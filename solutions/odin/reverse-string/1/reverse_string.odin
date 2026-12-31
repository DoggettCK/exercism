package reverse_string

import "core:strings"
import "core:unicode/utf8"

reverse :: proc(str: string) -> string {
	sb := strings.builder_make(0, len(str))
	graphemes, _, _, _ := utf8.decode_grapheme_clusters(str)
	defer delete(graphemes)

	#reverse for g in graphemes {
		strings.write_string(&sb, g.text)
	}

	return strings.to_string(sb)
}
