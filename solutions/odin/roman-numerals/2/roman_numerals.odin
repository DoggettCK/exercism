package roman_numerals

import "core:strings"

Numeral :: struct {
	value:  int,
	symbol: string,
}

@(rodata)
NUMERALS := [?]Numeral {
	{1000, "M"},
	{900, "CM"},
	{500, "D"},
	{400, "CD"},
	{100, "C"},
	{90, "XC"},
	{50, "L"},
	{40, "XL"},
	{10, "X"},
	{9, "IX"},
	{5, "V"},
	{4, "IV"},
	{1, "I"},
}

to_roman_numeral :: proc(decimal: int, allocator := context.allocator) -> string {
	sb := strings.builder_make(allocator = allocator)
	decimal := decimal

	for numeral in NUMERALS {
		for decimal >= numeral.value {
			strings.write_string(&sb, numeral.symbol)
			decimal -= numeral.value
		}
	}

	return strings.to_string(sb)
}
