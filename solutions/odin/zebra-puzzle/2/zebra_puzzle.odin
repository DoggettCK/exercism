package zebra_puzzle

import "core:fmt"

N_HOUSES :: 5
N_PERMS :: 120

Solution :: struct {
	drinks_water: Nationality,
	owns_zebra:   Nationality,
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

@(private = "file")
permutations: [N_PERMS][N_HOUSES]House

@(private = "file")
same_house :: proc(a, b: House) -> bool {
	return a == b
}

@(private = "file")
right_of :: proc(a, b: House) -> bool {
	return int(a) == int(b) + 1
}

@(private = "file")
next_to :: proc(a, b: House) -> bool {
	return abs(int(a) - int(b)) == 1
}

@(private = "file")
build_permutations :: proc(
	current: [N_HOUSES]House,
	used: bit_set[House],
	depth: int,
	count: ^int,
) {
	if depth == N_HOUSES {
		permutations[count^] = current
		count^ += 1
		return
	}

	current := current // mutable local copy

	for v in House {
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
colors_ok :: proc(color: [Color]House) -> bool {
	return right_of(color[.Green], color[.Ivory]) // 6
}

@(private = "file")
nationalities_ok :: proc(color: [Color]House, nationality: [Nationality]House) -> bool {
	return same_house(nationality[.Norwegian], .First) && // 10
		same_house(nationality[.Englishman], color[.Red]) && // 2
		next_to(nationality[.Norwegian], color[.Blue]) // 15
}

@(private = "file")
pets_ok :: proc(nationality: [Nationality]House, pet: [Pet]House) -> bool {
	return same_house(pet[.Dog], nationality[.Spaniard]) // 3
}

@(private = "file")
drinks_ok :: proc(
	color: [Color]House,
	nationality: [Nationality]House,
	drink: [Drink]House,
) -> bool {
	return same_house(drink[.Coffee], color[.Green]) && // 4
		same_house(drink[.Tea], nationality[.Ukrainian]) && // 5
		same_house(drink[.Milk], .Third) // 9
}

@(private = "file")
hobbies_ok :: proc(
	color: [Color]House,
	nationality: [Nationality]House,
	pet: [Pet]House,
	drink: [Drink]House,
	hobby: [Hobby]House,
) -> bool {
	return same_house(hobby[.Dancing], pet[.Snails]) && // 7
		same_house(hobby[.Painting], color[.Yellow]) && // 8
		next_to(hobby[.Reading], pet[.Fox]) && // 11
		next_to(hobby[.Painting], pet[.Horse]) && // 12
		same_house(hobby[.Football], drink[.OrangeJuice]) && // 13
		same_house(hobby[.Chess], nationality[.Japanese]) // 14
}

@(private = "file")
resident_of :: proc(nationality: [Nationality]House, house: House) -> Nationality {
	for h, n in nationality {
		if h == house {
			return n
		}
	}

	panic("No solution found")
}

@(private = "file")
solve_puzzle :: proc() -> Solution {
	init_permutations()

	for color_perm in permutations {
		color := transmute([Color]House)color_perm

		if !colors_ok(color) {
			continue
		}

		for nationality_perm in permutations {
			nationality := transmute([Nationality]House)nationality_perm

			if (!nationalities_ok(color, nationality)) {
				continue
			}

			for pet_perm in permutations {
				pet := transmute([Pet]House)pet_perm

				if (!pets_ok(nationality, pet)) {
					continue
				}

				for drink_perm in permutations {
					drink := transmute([Drink]House)drink_perm

					if (!drinks_ok(color, nationality, drink)) {
						continue
					}

					for hobby_perm in permutations {
						hobby := transmute([Hobby]House)hobby_perm

						if !hobbies_ok(color, nationality, pet, drink, hobby) {
							continue
						}

						return {
							resident_of(nationality, drink[.Water]),
							resident_of(nationality, pet[.Zebra]),
						}
					}
				}
			}
		}
	}

	panic("No solution found")
}

who_drinks_water :: proc() -> string {
	solution := solve_puzzle()
	return fmt.aprint(solution.drinks_water)
}

who_owns_the_zebra :: proc() -> string {
	solution := solve_puzzle()
	return fmt.aprint(solution.owns_zebra)
}
