package binary_search

find :: proc(haystack: []$T, needle: T) -> (index: int, found: bool) #optional_ok {
	left := 0
	right := len(haystack)

	for left < right {
		mid := left + (right - left) / 2

		switch {
		case haystack[mid] == needle:
			found = true
			index = mid
			return
		case haystack[mid] < needle:
			left = mid + 1
		case:
			right = mid
		}
	}

	return
}
