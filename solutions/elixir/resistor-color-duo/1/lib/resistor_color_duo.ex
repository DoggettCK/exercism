defmodule ResistorColorDuo do
  @resistors ~w(black brown red orange yellow green blue violet grey white)a
             |> Enum.with_index()
             |> Enum.into(%{})

  @doc """
  Calculate a resistance value from two colors
  """
  @spec value(colors :: [atom]) :: integer
  def value([color_one, color_two | _]) do
    [color_one, color_two]
    |> Enum.map(&Map.get(@resistors, &1))
    |> Integer.undigits()
  end
end
