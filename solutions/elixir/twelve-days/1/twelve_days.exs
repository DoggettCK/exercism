defmodule TwelveDays do
  @days ~w(first second third fourth fifth sixth seventh eighth ninth tenth eleventh twelfth)
  @counts ~w(a two three four five six seven eight nine ten eleven twelve)
  @gifts [
      "Partridge in a Pear Tree",
      "Turtle Doves",
      "French Hens",
      "Calling Birds",
      "Gold Rings",
      "Geese-a-Laying",
      "Swans-a-Swimming",
      "Maids-a-Milking",
      "Ladies Dancing",
      "Lords-a-Leaping",
      "Pipers Piping",
      "Drummers Drumming"
  ]
  for {day, index} <- @days |> Enum.with_index(1) do
    defp day(unquote(index)), do: unquote(day)
  end
  for {count, index} <- @counts |> Enum.with_index(1) do
    defp count(unquote(index)), do: unquote(count)
  end
  for {gift, index} <- @gifts |> Enum.with_index(1) do
    defp gift(unquote(index)), do: unquote(gift)
  end
  @doc """
  Given a `number`, return the song's verse for that specific day, including
  all gifts for previous days in the same line.
  """
  @spec verse(number :: integer) :: String.t()
  def verse(number) do
    "On the #{day(number)} day of Christmas my true love gave to me, #{count(number)} #{gifts(number, [])}."
  end

  defp gifts(1, results), do: [""] 
  defp gifts(number, results) do
    []
  end
  @doc """
  Given a `starting_verse` and an `ending_verse`, return the verses for each
  included day, one per line.
  """
  @spec verses(starting_verse :: integer, ending_verse :: integer) :: String.t()
  def verses(starting_verse, ending_verse) do
  end

  @doc """
  Sing all 12 verses, in order, one verse per line.
  """
  @spec sing():: String.t()
  def sing do
  end
end