defmodule Scrabble do
  @scores %{
            "AEIOULNRST" => 1,
            "DG" => 2,
            "BCMP" => 3,
            "FHVWY" => 4,
            "K" => 5,
            "JX" => 8,
            "QZ" => 10
          }
          |> Enum.reduce(%{}, fn {letters, score}, acc ->
            letters
            |> String.graphemes()
            |> Enum.reduce(acc, fn letter, inner_acc ->
              inner_acc
              |> Map.put(letter, score)
              |> Map.put(String.downcase(letter), score)
            end)
          end)

  @doc """
  Calculate the scrabble score for the word.
  """
  @spec score(String.t()) :: non_neg_integer
  def score(word) do
    word
    |> String.graphemes()
    |> Enum.sum_by(&Map.get(@scores, &1, 0))
  end
end
