defmodule IsbnVerifier do
  @doc """
    Checks if a string is a valid ISBN-10 identifier

    ## Examples

      iex> IsbnVerifier.isbn?("3-598-21507-X")
      true

      iex> IsbnVerifier.isbn?("3-598-2K507-0")
      false

  """
  @spec isbn?(String.t()) :: boolean
  def isbn?(isbn) do
    clean_isbn = Regex.replace(~r/[^\dX]/, isbn, "")

    cond do
      Regex.match?(~r/[^\dX-]/, isbn) ->
        false

      String.contains?(clean_isbn, "X") and not String.ends_with?(clean_isbn, "X") ->
        false

      String.length(clean_isbn) != 10 ->
        false

      true ->
        clean_isbn
        |> String.graphemes()
        |> Stream.map(&to_numbers/1)
        |> Stream.with_index(&{&1, 10 - &2})
        |> Stream.map(fn {a, b} -> a * b end)
        |> Enum.sum()
        |> Kernel.rem(11)
        |> Kernel.==(0)
    end
  end

  defp to_numbers("X"), do: 10
  defp to_numbers(x), do: String.to_integer(x)
end
