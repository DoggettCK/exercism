package proverb

import "core:fmt"

recite :: proc(items: []string) -> []string {
	if len(items) == 0 {
		return nil
	}

	result := make([dynamic]string, 0, len(items))

	for i in 1 ..< len(items) {
		append(&result, fmt.aprintf("For want of a {} the {} was lost.", items[i - 1], items[i]))
	}
	append(&result, fmt.aprintf("And all for the want of a {}.", items[0]))

	return result[:]
}
