package binary_search

find :: proc(haystack: []$T, needle: T) -> (index: int, found: bool) #optional_ok {
	left := 0
	right := len(haystack)

	for left < right {
		mid := left + (right - left) / 2

		if haystack[mid] == needle {
			return mid, true
		}

		if haystack[mid] < needle {
			left = mid + 1
		} else {
			right = mid
		}
	}

	return -1, false
}
