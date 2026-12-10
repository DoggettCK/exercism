package dnd_character

import "core:math/rand"

DIE_SIDES :: 6
DICE_ROLLS :: 4
BASE_HITPOINTS :: 10

Character :: struct {
	strength:     int,
	dexterity:    int,
	constitution: int,
	intelligence: int,
	wisdom:       int,
	charisma:     int,
	hitpoints:    int,
}

@(private = "file")
roll :: proc(sides: u32) -> int {
	return int(rand.uint32_max(sides) + 1)
}

modifier :: proc(score: int) -> int {
	return score / 2 - 5
}

ability :: proc() -> int {
	total := 0
	lowest := DIE_SIDES + 1

	for _ in 0 ..< DICE_ROLLS {
		value := roll(DIE_SIDES)

		total += value

		lowest = min(lowest, value)
	}

	return total - lowest
}

character :: proc() -> Character {
	c := Character {
		strength     = ability(),
		dexterity    = ability(),
		constitution = ability(),
		intelligence = ability(),
		wisdom       = ability(),
		charisma     = ability(),
	}

	c.hitpoints = BASE_HITPOINTS + modifier(c.constitution)

	return c
}
