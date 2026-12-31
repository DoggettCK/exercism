package yacht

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
	all_distinct := true

	for face in dice {
		total += face
		counts[face] += 1

		if counts[face] > 1 {
			all_distinct = false
		}
	}

	switch category {
	case .Ones, .Twos, .Threes, .Fours, .Fives, .Sixes:
		face := int(category) - int(Category.Ones) + 1
		return counts[face] * face
	case .Full_House:
		has_three, has_two := false, false
		for face in 1 ..= NUM_FACES {
			if counts[face] == 3 {
				has_three = true
			}
			if counts[face] == 2 {
				has_two = true
			}
		}
		return has_three && has_two ? total : 0
	case .Four_Of_A_Kind:
		for face in 1 ..= NUM_FACES {
			if counts[face] >= 4 {
				return face * 4
			}
		}

		return 0
	case .Little_Straight:
		return all_distinct && counts[6] == 0 ? 30 : 0
	case .Big_Straight:
		return all_distinct && counts[1] == 0 ? 30 : 0
	case .Choice:
		return total
	case .Yacht:
		return counts[dice[0]] == NUM_DICE ? 50 : 0
	case:
		return 0
	}
}
