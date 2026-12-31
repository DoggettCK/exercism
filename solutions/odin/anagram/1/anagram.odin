package anagram

import "core:strings"

find_anagrams :: proc(word: string, candidates: []string) -> []string {
	out: [dynamic]string

	for c in candidates {
		if is_anagram(word, c) {
			append(&out, c)
		}
	}

	return out[:]
}

@(private = "file")
is_anagram :: proc(subject, candidate: string) -> bool {
	lower_subject := strings.to_lower(subject)
	lower_candidate := strings.to_lower(candidate)
	defer {
		delete(lower_subject)
		delete(lower_candidate)
	}

	if lower_subject == lower_candidate {
		return false
	}

	counts := make(map[rune]int)
	defer delete(counts)

	for r in lower_subject {
		counts[r] += 1
	}

	for r in lower_candidate {
		counts[r] -= 1
	}


	for _, n in counts {
		if n != 0 {
			return false
		}
	}

	return true
}
