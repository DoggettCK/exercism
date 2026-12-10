defmodule ResistorColorTrio do
  @resistors ~w(black brown red orange yellow green blue violet grey white)a
             |> Enum.with_index()
             |> Enum.into(%{})
  @doc """
  Calculate the resistance value in ohms from resistor colors
  """
  @spec label(colors :: [atom]) :: {number, :ohms | :kiloohms | :megaohms | :gigaohms}
  def label([color_one, color_two, ohms | _]) do
    zeroes =
      @resistors
      |> Map.get(ohms)
      |> get_zeroes()

    value =
      [color_one, color_two]
      |> Enum.map(&Map.get(@resistors, &1))
      |> Kernel.++(zeroes)
      |> Integer.undigits()
      |> calculate_ohms(:ohms)
  end

  defp get_zeroes(n), do: [0] |> Stream.cycle() |> Enum.take(n)

  defp calculate_ohms(value, unit) when value >= 1_000 do
    value
    |> div(1_000)
    |> calculate_ohms(next_unit(unit))
  end

  defp calculate_ohms(value, unit), do: {value, unit}

  defp next_unit(:ohms), do: :kiloohms
  defp next_unit(:kiloohms), do: :megaohms
  defp next_unit(:megaohms), do: :gigaohms
end
