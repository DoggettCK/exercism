package series

Error :: enum {
	None,
	Invalid_Series_Length_Too_Large,
	Invalid_Series_Length_Zero,
	Invalid_Series_Length_Negative,
	Invalid_Sequence_Empty,
}

series :: proc(sequence: string, series_len: int) -> ([]string, Error) {
	switch {
	case len(sequence) == 0:
		return nil, .Invalid_Sequence_Empty
	case series_len < 0:
		return nil, .Invalid_Series_Length_Negative
	case series_len == 0:
		return nil, .Invalid_Series_Length_Zero
	case series_len > len(sequence):
		return nil, .Invalid_Series_Length_Too_Large
	}

	output_len := len(sequence) - series_len + 1

	out := make([]string, output_len)

	for i in 0 ..< output_len {
		out[i] = sequence[i:i + series_len]
	}

	return out, .None
}
