package space_age

SECONDS_PER_EARTH_YEAR :: 365.25 * 24 * 60 * 60

Planet :: enum {
	Mercury,
	Venus,
	Earth,
	Mars,
	Jupiter,
	Saturn,
	Uranus,
	Neptune,
}

// Orbital period in Earth years.
@(rodata)
orbital_period := [Planet]f64 {
	.Mercury = 0.2408467,
	.Venus   = 0.61519726,
	.Earth   = 1.0,
	.Mars    = 1.8808158,
	.Jupiter = 11.862615,
	.Saturn  = 29.447498,
	.Uranus  = 84.016846,
	.Neptune = 164.79132,
}

age :: proc(planet: Planet, seconds: int) -> f64 {
	earth_years := f64(seconds) / SECONDS_PER_EARTH_YEAR
	return earth_years / orbital_period[planet]
}
