defmodule KitchenCalculator do
  @volume_map %{
    cup: 240,
    fluid_ounce: 30,
    teaspoon: 5,
    tablespoon: 15,
    milliliter: 1
  }

  def get_volume({_volume, value}), do: value

  def to_milliliter({unit, value}) do
    {:milliliter, Map.get(@volume_map, unit) * value}
  end

  def from_milliliter({:milliliter, value}, unit) do
    {unit, value / Map.get(@volume_map, unit)}
  end

  def convert(volume_pair, unit) do
    volume_pair
    |> to_milliliter()
    |> from_milliliter(unit)
  end
end
