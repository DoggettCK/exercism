package proverb

import "core:fmt"
// input := []string{"nail", "shoe", "horse", "rider", "message", "battle", "kingdom"}
// expected := []string {
// 	"For want of a nail the shoe was lost.",
// 	"For want of a shoe the horse was lost.",
// 	"For want of a horse the rider was lost.",
// 	"For want of a rider the message was lost.",
// 	"For want of a message the battle was lost.",
// 	"For want of a battle the kingdom was lost.",
// 	"And all for the want of a nail.",
// }
recite :: proc(items: []string) -> []string {
	result := make([dynamic]string)

	if len(items) > 0 {
		for i := 1; i < len(items); i += 1 {
			append(
				&result,
				fmt.aprintf("For want of a {} the {} was lost.", items[i - 1], items[i]),
			)
		}
		append(&result, fmt.aprintf("And all for the want of a {}.", items[0]))
	}

	return result[:]
}
