defmodule House do
  @lines [
    "the malt that lay in",
    "the rat that ate",
    "the cat that killed",
    "the dog that worried",
    "the cow with the crumpled horn that tossed",
    "the maiden all forlorn that milked",
    "the man all tattered and torn that kissed",
    "the priest all shaven and shorn that married",
    "the rooster that crowed in the morn that woke",
    "the farmer sowing his corn that kept",
    "the horse and the hound and the horn that belonged to"
  ]

  @doc """
  Return verses of the nursery rhyme 'This is the House that Jack Built'.
  """
  @spec recite(start :: integer, stop :: integer) :: String.t()
  def recite(start, stop) do
    start..stop
    |> Enum.map(&verse/1)
    |> Enum.map(&String.trim/1)
    |> Enum.join("\n")
    |> Kernel.<>("\n")
  end

  defp verse(verse_number) when verse_number <= 1 do
    "This is the house that Jack built.\n"
  end

  defp verse(verse_number) do
    lines =
      @lines
      |> Enum.take(verse_number - 1)
      |> Enum.reverse()
      |> Enum.join(" ")

    "This is #{lines} the house that Jack built.\n"
  end
end
