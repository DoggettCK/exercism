defmodule StringSeries do
  @doc """
  Given a string `s` and a positive integer `size`, return all substrings
  of that size. If `size` is greater than the length of `s`, or less than 1,
  return an empty list.
  """
  @spec slices(s :: String.t(), size :: integer) :: list(String.t())
  def slices(s, size) do
    make_slices(s, size, String.length(s), [])
  end

  defp make_slices(_s, size, _str_length, _results) when size <= 0, do: []
  defp make_slices(s, size, str_length, results) when size > str_length, do: []

  defp make_slices(s, size, str_length, results) do
    0..(str_length - size)
    |> Enum.map(&String.slice(s, &1, size))
  end
end
