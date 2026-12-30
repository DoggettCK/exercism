package allergies

Allergen :: enum {
	Eggs,
	Peanuts,
	Shellfish,
	Strawberries,
	Tomatoes,
	Chocolate,
	Pollen,
	Cats,
}
Allergens :: bit_set[Allergen]

allergic_to :: proc(score: int, allergen: Allergen) -> bool {
	return allergen in transmute(Allergens)u8(score)
}

list :: proc(score: int) -> []Allergen {
	out: [dynamic]Allergen

	for a in transmute(Allergens)u8(score) {
		append(&out, a)
	}

	return out[:]
}
