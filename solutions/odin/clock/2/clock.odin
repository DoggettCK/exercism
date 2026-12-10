package clock

import "core:fmt"

MINUTES_PER_HOUR :: 60
MINUTES_PER_DAY :: 24 * MINUTES_PER_HOUR

Clock :: struct {
	total_minutes: int,
}

create_clock :: proc(hour, minute: int) -> Clock {
	clock := Clock{hour * MINUTES_PER_HOUR}

	add(&clock, minute)

	return clock
}

to_string :: proc(clock: Clock) -> string {
	hours := clock.total_minutes / MINUTES_PER_HOUR
	minutes := clock.total_minutes % MINUTES_PER_HOUR

	return fmt.aprintf("%02d:%02d", hours, minutes, allocator = context.allocator)
}

add :: proc(clock: ^Clock, minutes: int) {
	clock.total_minutes += minutes
	clock.total_minutes %%= MINUTES_PER_DAY
}

subtract :: proc(clock: ^Clock, minutes: int) {
	add(clock, -minutes)
}

equals :: proc(a, b: Clock) -> bool {
	return a == b
}
