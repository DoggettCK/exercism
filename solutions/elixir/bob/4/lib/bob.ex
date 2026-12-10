defmodule Bob do
  @spec hey(String.t()) :: String.t()
  def hey(input) do
    input = String.trim(input)
    silent = silent?(input)
    shouting = shouting?(input)
    question = question?(input)

    cond do
      silent -> "Fine. Be that way!"
      shouting and question -> "Calm down, I know what I'm doing!"
      shouting -> "Whoa, chill out!"
      question -> "Sure."
      true -> "Whatever."
    end
  end

  defp silent?(input), do: input == ""
  defp shouting?(input), do: String.upcase(input) == input and String.downcase(input) != input
  defp question?(input), do: String.ends_with?(input, "?")
end
