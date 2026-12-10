defmodule AllYourBase do
  @doc """
  Given a number in input base, represented as a sequence of digits, converts it to output base,
  or returns an error tuple if either of the bases are less than 2
  """

  @spec convert(list, integer, integer) :: {:ok, list} | {:error, String.t()}

  def convert(_digits, input_base, _output_base) when input_base < 2,
    do: {:error, "input base must be >= 2"}

  def convert(_digits, _input_base, output_base) when output_base < 2,
    do: {:error, "output base must be >= 2"}

  def convert(digits, input_base, output_base) do
    digits
    |> Enum.reverse()
    |> Enum.with_index()
    |> Enum.reduce_while(0, fn {x, i}, acc ->
      if x < 0 || x >= input_base do
        {:halt, {:error, "all digits must be >= 0 and < input base"}}
      else
        {:cont, acc + x * input_base ** i}
      end
    end)
    |> convert_to(output_base)
  end

  defp convert_to(num, base, result \\ [])
  defp convert_to({:error, _} = error, _, _), do: error
  defp convert_to(0, _, []), do: {:ok, [0]}
  defp convert_to(0, _, results), do: {:ok, results}
  defp convert_to(num, base, results) when num < base, do: {:ok, [num | results]}

  defp convert_to(num, base, result) do
    convert_to(div(num, base), base, [rem(num, base) | result])
  end
end
