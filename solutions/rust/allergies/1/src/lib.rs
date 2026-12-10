pub struct Allergies {
    allergens: Vec<Allergen>,
}

#[derive(Debug, PartialEq, Eq, Clone, Copy)]
pub enum Allergen {
    Eggs = 1,
    Peanuts = 2,
    Shellfish = 4,
    Strawberries = 8,
    Tomatoes = 16,
    Chocolate = 32,
    Pollen = 64,
    Cats = 128,
}

impl Allergies {
    const ALL_ALLERGENS: [Allergen; 8] = [
        Allergen::Eggs,
        Allergen::Peanuts,
        Allergen::Shellfish,
        Allergen::Strawberries,
        Allergen::Tomatoes,
        Allergen::Chocolate,
        Allergen::Pollen,
        Allergen::Cats,
    ];

    pub fn new(score: u32) -> Self {
        let mut allergens = Vec::<Allergen>::new();

        for allergen in Self::ALL_ALLERGENS {
            if score & (allergen as u32) == (allergen as u32) {
                allergens.push(allergen);
            }
        }

        return Allergies {
            allergens: allergens,
        };
    }

    pub fn is_allergic_to(&self, allergen: &Allergen) -> bool {
        return self.allergens.contains(allergen);
    }

    pub fn allergies(&self) -> Vec<Allergen> {
        return self.allergens.clone();
    }
}
