package clock

import "core:fmt"

MINUTES_PER_HOUR :: 60
MINUTES_PER_DAY :: 24 * MINUTES_PER_HOUR

Clock :: struct {
	minutes: int,
	hours:   int,
}

create_clock :: proc(hour, minute: int) -> Clock {
	total_minutes: int = (hour * MINUTES_PER_HOUR + minute) % MINUTES_PER_DAY
	if (total_minutes < 0) {
		total_minutes += MINUTES_PER_DAY
	}

	return Clock {
		hours = total_minutes / MINUTES_PER_HOUR,
		minutes = total_minutes % MINUTES_PER_HOUR,
	}
}

to_string :: proc(clock: Clock) -> string {
	return fmt.aprintf("%02d:%02d", clock.hours, clock.minutes)
}

add :: proc(clock: ^Clock, minutes: int) {
	new_clock := create_clock(clock.hours, clock.minutes + minutes)

	clock.hours = new_clock.hours
	clock.minutes = new_clock.minutes
}

subtract :: proc(clock: ^Clock, minutes: int) {
	new_clock := create_clock(clock.hours, clock.minutes - minutes)

	clock.hours = new_clock.hours
	clock.minutes = new_clock.minutes
}

equals :: proc(clock1, clock2: Clock) -> bool {
	return clock1.hours == clock2.hours && clock1.minutes == clock2.minutes
}
