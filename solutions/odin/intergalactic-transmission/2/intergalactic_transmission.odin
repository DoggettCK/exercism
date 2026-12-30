package intergalactic_transmission

import "core:math/bits"

@(private = "file")
DATA_BITS :: 7

transmit_sequence :: proc(msg: []u8, allocator := context.allocator) -> []u8 {
	seq := make([dynamic]u8, 0, (len(msg) * 8 + DATA_BITS - 1) / DATA_BITS, allocator)

	accum, pending: u16

	for b in msg {
		accum = (accum << 8) | u16(b)
		pending += 8
		for pending >= DATA_BITS {
			pending -= DATA_BITS
			append(&seq, with_parity(u8(accum >> pending)))
		}
	}

	if pending > 0 {
		append(&seq, with_parity(u8(accum << (DATA_BITS - pending))))
	}

	return seq[:]
}

decode_message :: proc(seq: []u8, allocator := context.allocator) -> ([]u8, bool) {
	for b in seq {
		if !has_even_parity(b) {
			return nil, false
		}
	}

	out := make([dynamic]u8, 0, len(seq) * DATA_BITS / 8, allocator)
	accum, pending: u16

	for b in seq {
		accum = (accum << DATA_BITS) | u16(b) >> 1
		pending += DATA_BITS
		for pending >= 8 {
			pending -= 8
			append(&out, u8(accum >> pending))
		}
	}

	return out[:], true
}

@(private = "file")
with_parity :: proc(data: u8) -> u8 {
	// assumes we only care about the lowest 7 bits, safe because we
	// shift the high bit out.
	b: u8 = data << 1
	return b | (bits.count_ones(b) % 2)
}

@(private = "file")
has_even_parity :: proc(b: u8) -> bool {
	return bits.count_ones(b) & 1 == 0
}
