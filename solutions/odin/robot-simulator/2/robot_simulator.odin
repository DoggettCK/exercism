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

// per-heading step deltas
@(rodata)
DELTAS := [Heading]Position {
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
	return Robot{pos = {x, y}, hd = dir}
}

follow_commands :: proc(r: ^Robot, cmds: string) {
	for cmd in cmds {
		switch cmd {
		case 'L':
			turn(r, -1)
		case 'R':
			turn(r, 1)
		case 'A':
			advance(r)
		}
	}
}

@(private = "file")
turn :: proc(r: ^Robot, steps: int) {
	r.hd = Heading((int(r.hd) + steps) %% len(Heading))
}

@(private = "file")
advance :: proc(r: ^Robot) {
	delta := DELTAS[r.hd]

	r.pos.x += delta.x
	r.pos.y += delta.y
}
