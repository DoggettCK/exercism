package yacht

import "core:slice"

NUM_DICE :: 5
NUM_FACES :: 6

Category :: enum {
	Ones,
	Twos,
	Threes,
	Fours,
	Fives,
	Sixes,
	Full_House,
	Four_Of_A_Kind,
	Little_Straight,
	Big_Straight,
	Yacht,
	Choice,
}

Roll :: [NUM_DICE]int

score :: proc(dice: Roll, category: Category) -> int {
	counts: [NUM_FACES + 1]int
	total := 0

	for face in dice {
		total += face
		counts[face] += 1
	}

	switch category {
	case .Ones, .Twos, .Threes, .Fours, .Fives, .Sixes:
		face := int(category) + 1
		return counts[face] * face
	case .Full_House:
		return slice.contains(counts[:], 3) && slice.contains(counts[:], 2) ? total : 0
	case .Four_Of_A_Kind:
		for count, face in counts {
			if count >= 4 {
				return face * 4
			}
		}

		return 0
	case .Little_Straight:
		return counts == [NUM_FACES + 1]int{0, 1, 1, 1, 1, 1, 0} ? 30 : 0
	case .Big_Straight:
		return counts == [NUM_FACES + 1]int{0, 0, 1, 1, 1, 1, 1} ? 30 : 0
	case .Choice:
		return total
	case .Yacht:
		return counts[dice[0]] == NUM_DICE ? 50 : 0
	}

	return 0
}
