package resistor_color

Color :: enum {
	Black,
	Brown,
	Red,
	Orange,
	Yellow,
	Green,
	Blue,
	Violet,
	Grey,
	White,
}

code :: proc(color: Color) -> int {
	return int(color)
}

// Please fill in the return type.
colors :: proc() -> [len(Color)]Color {
	out: [len(Color)]Color

	for c, i in Color {
		out[i] = c
	}

	return out
}
