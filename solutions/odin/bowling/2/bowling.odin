package bowling

MAX_ROLLS :: 21
MAX_PINS :: 10
MAX_FRAMES :: 10

Game :: struct {
	rolls:      [MAX_ROLLS]int,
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
	return {}
}

roll :: proc(g: ^Game, pins: int) -> Error {
	if g.complete {
		return .Game_Over
	}

	if pins < 0 || pins > MAX_PINS {
		return .Roll_Not_Between_1_And_10
	}

	if pending, ok := g.pending.?; ok && pending + pins > MAX_PINS {
		return .Rolls_in_Frame_Exceed_10_Points
	}

	g.rolls[g.roll_idx] = pins
	g.roll_idx += 1

	// Bonus rolls
	if g.frame == MAX_FRAMES {
		// If first bonus roll isn't a strike, stay in pending so
		// the check above limits the second bonus roll.
		if pins < MAX_PINS && g.pending == nil {
			g.pending = pins
		} else {
			g.pending = nil
		}

		g.bonus_left -= 1
		g.complete = g.bonus_left == 0

		return .None
	}

	if first, ok := g.pending.?; ok {
		end_frame(g, 1 if first + pins == MAX_PINS else 0) // spare or open
	} else if pins == MAX_PINS {
		end_frame(g, 2) // strike
	} else {
		g.pending = pins
	}

	return .None
}

score :: proc(g: Game) -> (int, Error) {
	if !g.complete {
		return 0, .Game_Not_Over
	}

	r := g.rolls
	i := 0 // index of first roll of current frame
	total := 0

	for _ in 0 ..< MAX_FRAMES {
		switch {
		case r[i] == MAX_PINS:
			// Strike
			total += MAX_PINS + r[i + 1] + r[i + 2]
			i += 1
		case r[i] + r[i + 1] == MAX_PINS:
			// Spare
			total += MAX_PINS + r[i + 2]
			i += 2
		case:
			// Open frame
			total += r[i] + r[i + 1]
			i += 2
		}
	}

	return total, .None
}

@(private = "file")
end_frame :: proc(g: ^Game, bonus_rolls: int) {
	g.pending = nil
	g.frame += 1

	if g.frame == MAX_FRAMES {
		g.bonus_left = bonus_rolls
		g.complete = bonus_rolls == 0
	}
}
