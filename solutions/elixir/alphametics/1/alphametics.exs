defmodule Alphametics do
  @type puzzle :: binary
  @type solution :: %{required(?A..?Z) => 0..9}

  @doc """
  Takes an alphametics puzzle and returns a solution where every letter
  replaced by its number will make a valid equation. Returns `nil` when
  there is no valid solution to the given puzzle.

  ## Examples

    iex> Alphametics.solve("I + BB == ILL")
    %{?I => 1, ?B => 9, ?L => 0}

    iex> Alphametics.solve("A == B")
    nil
  """
  @spec solve(puzzle) :: solution | nil
  def solve(puzzle) do
    first_letters =
      Regex.scan(~r/\b\w/, puzzle)
      |> List.flatten()
      |> Enum.uniq()
      |> Enum.sort()

    all_letters =
      Regex.scan(~r/\w/, puzzle)
      |> List.flatten()
      |> Enum.uniq()
      |> Enum.sort()

    [equation, sum] = String.split(puzzle, " == ")
    words = String.split(equation, " + ")

    initial_state = %{
      first_letters: first_letters,
      all_letters: all_letters,
      words: words,
      sum: sum
    }

    letter_count = length(all_letters)

    0..9
    |> Enum.to_list()
    |> permutations(letter_count)
    |> Enum.find_value(fn numbers ->
      find_solution(initial_state, numbers)
    end)
  end

  defp find_solution(state, numbers) do
    %{
      first_letters: first_letters,
      all_letters: all_letters,
      words: words,
      sum: sum
    } = state

    # All letters have a unique mapping to a number
    mapping =
      all_letters
      |> Enum.zip(numbers)
      |> Enum.into(%{}, fn {letter, number} -> {letter, to_string(number)} end)

    invalid_leading_zero =
      Enum.find_value(first_letters, fn(x) -> Map.get(mapping, x) == "0" end)

    if invalid_leading_zero do
      false
    else
      if adds_up?(words, sum, mapping) do
        mapping
        |> Enum.into(%{}, fn {k, v} -> {k |> to_charlist() |> hd(), String.to_integer(v)} end)
      else
        false
      end
    end
  end

  defp adds_up?(words, sum, mapping) do
    expected_sum = to_number(sum, mapping)

    words
    |> Enum.map(&(to_number(&1, mapping)))
    |> Enum.sum()
    |> Kernel.==(expected_sum)
  end

  defp to_number(word, mapping) do
    mapping
    |> Enum.reduce(word, fn ({letter, number}, acc) ->
      String.replace(acc, letter, number)
    end)
    |> String.to_integer()
  end

  def permutations(list), do: permutations(list, length(list))
  def permutations([], _), do: [[]]
  def permutations(_, 0), do: [[]]

  def permutations(list, n) do
    for x <- list,
        y <- permutations(list -- [x], n - 1),
        do: [x | y]
  end
end
