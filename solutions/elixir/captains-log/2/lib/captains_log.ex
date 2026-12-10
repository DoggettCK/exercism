defmodule CaptainsLog do
  @planetary_classes ["D", "H", "J", "K", "L", "M", "N", "R", "T", "Y"]

  def random_planet_class(), do: Enum.random(@planetary_classes)

  def random_ship_registry_number(), do: "NCC-#{Enum.random(1000..9999)}"

  defp random_float(min_inclusive, max_inclusive) do
    r = :rand.uniform() * max_inclusive

    if r >= min_inclusive and r <= max_inclusive do
      r
    else
      random_float(min_inclusive, max_inclusive)
    end
  end

  def random_stardate(), do: random_float(41000.0, 42000.0)

  def format_stardate(stardate) when is_float(stardate),
    do: to_string(:io_lib.format('~.1f', [stardate]))

  def format_stardate(_) do
    raise ArgumentError
  end
end
