package bowling

MAXIMUM_ROLLS :: 21

Game :: struct {
	rolls:      [MAXIMUM_ROLLS]int,
	roll_idx:   int,
	complete:   bool,
	frame:      int,
	pending:    Maybe(int),
	bonus_left: int,
}

Error :: enum {
	None,
	Game_Over,
	Game_Not_Over,
	Roll_Not_Between_1_And_10,
	Rolls_in_Frame_Exceed_10_Points,
}

new_game :: proc() -> Game {
	return Game{}
}

roll :: proc(g: ^Game, pins: int) -> Error {
	if g.complete {
		return .Game_Over
	}

	if pins < 0 || pins > 10 {
		return .Roll_Not_Between_1_And_10
	}

	if pending, ok := g.pending.?; ok && pending + pins > 10 {
		return .Rolls_in_Frame_Exceed_10_Points
	}

	g.rolls[g.roll_idx] = pins
	g.roll_idx += 1

	// Bonus rolls
	if g.frame == 10 {
		// If first bonus roll isn't a strike, stay in pending so
		// the check above limits the second bonus roll.
		if pins < 10 && g.pending == nil {
			g.pending = pins
		} else {
			g.pending = nil
		}

		g.bonus_left -= 1
		g.complete = g.bonus_left == 0

		return .None
	}

	frame_over: Maybe(int) = 0

	if g.pending == nil {
		if pins == 10 {
			frame_over = 2 // Strike, frame over, 2 bonus rolls
		} else {
			g.pending = pins
			frame_over = nil // first roll, frame not over
		}
	} else {
		if g.pending.? + pins == 10 {
			frame_over = 1 // Spare, frame over, 1 bonus roll
		} else {
			frame_over = 0
		}
	}

	if bonus, ok := frame_over.?; ok {
		g.pending = nil
		g.frame += 1
		if g.frame == 10 {
			g.bonus_left = bonus
			g.complete = bonus == 0
		}
	}

	return .None
}

score :: proc(g: Game) -> (total: int, err: Error) {
	if !g.complete {
		err = .Game_Not_Over

		return
	}

	r := g.rolls
	i := 0 // index of first roll of current frame
	total = 0

	for _ in 0 ..< 10 {
		if r[i] == 10 {
			// Strike
			total += 10 + r[i + 1] + r[i + 2]
			i += 1
		} else if r[i] + r[i + 1] == 10 {
			// Spare
			total += 10 + r[i + 2]
			i += 2
		} else {
			// Open frame
			total += r[i] + r[i + 1]
			i += 2
		}
	}

	return total, .None
}
