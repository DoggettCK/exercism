defmodule Proverb do
  @doc """
  Generate a proverb from a list of strings.
  """
  @spec recite(strings :: [String.t()]) :: String.t()
  def recite([]), do: ""

  def recite([head | _] = strings) do
    ["And all for the want of a #{head}.\n" | build_lines(strings)]
    |> Enum.reverse()
    |> Enum.join("\n")
  end

  defp build_lines(strings, results \\ [])
  defp build_lines([_], results), do: results

  defp build_lines([a, b | rest], results) do
    build_lines([b | rest], ["For want of a #{a} the #{b} was lost." | results])
  end
end
