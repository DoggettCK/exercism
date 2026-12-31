package zebra_puzzle

import "core:strings"

N_HOUSES :: 5
N_PERMS :: 120

@(private = "file")
permutations: [N_PERMS][N_HOUSES]int

Solution :: struct {
	drinks_water: string,
	owns_zebra:   string,
}

Color :: enum {
	Red,
	Green,
	Ivory,
	Yellow,
	Blue,
}

Nationality :: enum {
	Norwegian,
	Englishman,
	Spaniard,
	Ukrainian,
	Japanese,
}

Pet :: enum {
	Dog,
	Snails,
	Fox,
	Horse,
	Zebra,
}

Drink :: enum {
	Coffee,
	Tea,
	Milk,
	OrangeJuice,
	Water,
}

Hobby :: enum {
	Dancing,
	Painting,
	Reading,
	Football,
	Chess,
}

House :: enum {
	First,
	Second,
	Third,
	Fourth,
	Fifth,
}

NationalityNames := [?]string{"Norwegian", "Englishman", "Spaniard", "Ukrainian", "Japanese"}


@(private = "file")
same_house :: proc(a, b: int) -> bool {
	return a == b
}

@(private = "file")
right_of :: proc(a, b: int) -> bool {
	return a == b + 1
}

@(private = "file")
next_to :: proc(a, b: int) -> bool {
	return abs(a - b) == 1
}

@(private = "file")
build_permutations :: proc(
	current: [N_HOUSES]int,
	used: bit_set[0 ..< N_HOUSES],
	depth: int,
	count: ^int,
) {
	if depth == N_HOUSES {
		permutations[count^] = current
		count^ += 1
		return
	}

	current := current // mutable local copy

	for v in 0 ..< N_HOUSES {
		if v in used {
			continue
		}

		current[depth] = v
		build_permutations(current, used + {v}, depth + 1, count)
	}
}

@(private = "file")
init_permutations :: proc() {
	count := 0
	build_permutations({}, {}, 0, &count)
}

// Each check runs at the shallowest loop where all its categories are known.
// Numbers refer to the clues in README.md.
@(private = "file")
colors_ok :: proc(color: [N_HOUSES]int) -> bool {
	return right_of(color[Color.Green], color[Color.Ivory]) // 6
}

nationalities_ok :: proc(color: [N_HOUSES]int, nationality: [N_HOUSES]int) -> bool {
	return same_house(nationality[Nationality.Norwegian], int(House.First)) && // 10
		same_house(nationality[Nationality.Englishman], color[Color.Red]) && // 2
		next_to(nationality[Nationality.Norwegian], color[Color.Blue]) // 15
}

pets_ok :: proc(nationality: [N_HOUSES]int, pet: [N_HOUSES]int) -> bool {
	return same_house(pet[Pet.Dog], nationality[Nationality.Spaniard]) // 3
}
drinks_ok :: proc(color: [N_HOUSES]int, nationality: [N_HOUSES]int, drink: [N_HOUSES]int) -> bool {
	return same_house(drink[Drink.Coffee], color[Color.Green]) && // 4
		same_house(drink[Drink.Tea], nationality[Nationality.Ukrainian]) && // 5
		same_house(drink[Drink.Milk], int(House.Third)) // 9
}

hobbies_ok :: proc(
	color: [N_HOUSES]int,
	nationality: [N_HOUSES]int,
	pet: [N_HOUSES]int,
	drink: [N_HOUSES]int,
	hobby: [N_HOUSES]int,
) -> bool {
	return same_house(hobby[Hobby.Dancing], pet[Pet.Snails]) && // 7
		same_house(hobby[Hobby.Painting], color[Color.Yellow]) && // 8
		next_to(hobby[Hobby.Reading], pet[Pet.Fox]) && // 11
		next_to(hobby[Hobby.Painting], pet[Pet.Horse]) && // 12
		same_house(hobby[Hobby.Football], drink[Drink.OrangeJuice]) && // 13
		same_house(hobby[Hobby.Chess], nationality[Nationality.Japanese]) // 14
}

@(private = "file")
resident_of :: proc(nationality: [N_HOUSES]int, house: int) -> string {
	for i in 0 ..< N_HOUSES {
		if nationality[i] == house {
			return NationalityNames[i]
		}
	}

	return ""
}

@(private = "file")
solve_puzzle :: proc() -> Solution {
	init_permutations()

	for color in permutations {
		if !colors_ok(color) {
			continue
		}

		for nationality in permutations {
			if (!nationalities_ok(color, nationality)) {
				continue
			}

			for pet in permutations {
				if (!pets_ok(nationality, pet)) {
					continue
				}

				for drink in permutations {
					if (!drinks_ok(color, nationality, drink)) {
						continue
					}

					for hobby in permutations {
						if !hobbies_ok(color, nationality, pet, drink, hobby) {
							continue
						}

						return {
							resident_of(nationality, drink[Drink.Water]),
							resident_of(nationality, pet[Pet.Zebra]),
						}
					}
				}
			}
		}
	}

	return {}
}

who_drinks_water :: proc() -> string {
	solution := solve_puzzle()
	return strings.clone(solution.drinks_water)
}

who_owns_the_zebra :: proc() -> string {
	solution := solve_puzzle()
	return strings.clone(solution.owns_zebra)
}
