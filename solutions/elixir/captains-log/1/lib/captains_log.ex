defmodule CaptainsLog do
  @planetary_classes ["D", "H", "J", "K", "L", "M", "N", "R", "T", "Y"]

  def random_planet_class(), do: Enum.random(@planetary_classes)

  defp random_int(min_inclusive, max_inclusive) do
    r = :rand.uniform(max_inclusive)

    if r >= min_inclusive and r <= max_inclusive do
      r
    else
      random_int(min_inclusive, max_inclusive)
    end
  end

  defp random_float(min_inclusive, max_inclusive) do
    r = :rand.uniform() * max_inclusive

    if r >= min_inclusive and r <= max_inclusive do
      r
    else
      random_float(min_inclusive, max_inclusive)
    end
  end

  def random_ship_registry_number(), do: "NCC-#{random_int(1000, 9999)}"

  def random_stardate(), do: random_float(41000.0, 42000.0)

  def format_stardate(stardate) when is_float(stardate),
    do: stardate |> Float.round(1) |> to_string()

  def format_stardate(stardate) do
    raise ArgumentError
  end
end
