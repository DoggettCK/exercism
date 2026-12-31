package intergalactic_transmission

import "core:math/bits"

DATA_BITS :: 7
BIT_MASK :: 0xFE

transmit_sequence :: proc(msg: []u8) -> (seq: []u8) {
	out: [dynamic]u8

	accum, bits: u16

	for i in msg {
		accum = (accum << 8) | u16(i)
		bits += 8
		for bits >= DATA_BITS {
			bits -= DATA_BITS
			append(&out, with_parity(u8(accum >> bits)))
		}
	}
	if (bits > 0) {
		append(&out, with_parity(u8(accum << (DATA_BITS - bits))))
	}

	return out[:]
}

decode_message :: proc(seq: []u8) -> (msg: []u8, okay: bool) {
	out: [dynamic]u8
	accum, bits: u16
	for i in seq {
		if !check_parity(i) {
			delete(out)
			return nil, false
		}
		accum = (accum << DATA_BITS) | u16(i) >> 1
		bits += DATA_BITS
		for bits >= 8 {
			bits -= 8
			append(&out, u8(accum >> bits))
		}
	}

	return out[:], true
}

@(private = "file")
with_parity :: proc(data: u8) -> u8 {
	// assumes we only care about the lowest 7 bits
	byte: u8 = data << 1
	return byte | (bits.count_ones(byte) % 2)
}

@(private = "file")
check_parity :: proc(byte: u8) -> bool {
	return (byte & 0x01) == (bits.count_ones(byte & BIT_MASK) % 2)
}
