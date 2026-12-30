package roman_numerals

import "core:strings"

Numeral :: struct {
	value:  int,
	symbol: string,
}

NUMERALS := []Numeral {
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

to_roman_numeral :: proc(decimal: int) -> string {
	sb := strings.builder_make()

	number := decimal

	for numeral in NUMERALS {
		for number >= numeral.value {
			strings.write_string(&sb, numeral.symbol)
			number -= numeral.value
		}
	}

	return strings.to_string(sb)
}
