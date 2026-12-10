package all_your_base

import "core:slice"

Error :: enum {
	None,
	Invalid_Input_Digit,
	Input_Base_Too_Small,
	Output_Base_Too_Small,
	Unimplemented,
}

rebase :: proc(input_base: int, digits: []int, output_base: int) -> ([]int, Error) {
	if (input_base < 2) {
		return nil, .Input_Base_Too_Small
	}

	if (output_base < 2) {
		return nil, .Output_Base_Too_Small
	}

	input := 0

	l := len(digits)

	for i := 0; i < l; i += 1 {
		if digits[i] < 0 || digits[i] >= input_base {
			return nil, .Invalid_Input_Digit
		}

		input = input * input_base + digits[i]
	}

	if input == 0 {
		output := make([]int, 1)

		return output, .None
	}
	count := 0
	for i := input; i > 0; i /= output_base {
		count += 1
	}

	output := make([]int, count)

	for i := count - 1; i >= 0; i -= 1 {
		output[i] = input % output_base
		input /= output_base
	}

	return output, .None
}
