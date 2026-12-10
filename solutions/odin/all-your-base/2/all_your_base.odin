package all_your_base

Error :: enum {
	None,
	Invalid_Input_Digit,
	Input_Base_Too_Small,
	Output_Base_Too_Small,
}

rebase :: proc(input_base: int, digits: []int, output_base: int) -> ([]int, Error) {
	if (input_base < 2) {
		return nil, .Input_Base_Too_Small
	}

	if (output_base < 2) {
		return nil, .Output_Base_Too_Small
	}

	value := 0

	l := len(digits)

	for i := 0; i < l; i += 1 {
		if digits[i] < 0 || digits[i] >= input_base {
			return nil, .Invalid_Input_Digit
		}

		value = value * input_base + digits[i]
	}

	count := 1
	for v := value / output_base; v > 0; v /= output_base {
		count += 1
	}

	output := make([]int, count)

	for i := count - 1; i >= 0; i -= 1 {
		output[i] = value % output_base
		value /= output_base
	}

	return output, .None
}
