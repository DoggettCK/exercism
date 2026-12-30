package robot_simulator

Heading :: enum {
	North,
	East,
	South,
	West,
}

Position :: struct {
	x: int,
	y: int,
}

@(rodata)
// abuse position by storing directional deltas
STEPS := [Heading]Position {
	.North = {0, 1},
	.East  = {1, 0},
	.South = {0, -1},
	.West  = {-1, 0},
}

Robot :: struct {
	pos: Position,
	hd:  Heading,
}

create_robot :: proc(x, y: int, dir: Heading) -> Robot {
	return Robot{{x, y}, dir}
}

follow_commands :: proc(r: ^Robot, cmds: string) {
	for cmd in cmds {
		switch cmd {
		case 'L':
			turn_left(r)
		case 'R':
			turn_right(r)
		case 'A':
			advance(r)
		}

	}
}

@(private = "file")
turn_left :: proc(r: ^Robot) {
	switch r.hd {
	case .North:
		r.hd = .West
	case .East:
		r.hd = .North
	case .South:
		r.hd = .East
	case .West:
		r.hd = .South
	}
}

@(private = "file")
turn_right :: proc(r: ^Robot) {
	switch r.hd {
	case .North:
		r.hd = .East
	case .East:
		r.hd = .South
	case .South:
		r.hd = .West
	case .West:
		r.hd = .North
	}
}

@(private = "file")
advance :: proc(r: ^Robot) {
	delta := STEPS[r.hd]

	r.pos.x += delta.x
	r.pos.y += delta.y
}
