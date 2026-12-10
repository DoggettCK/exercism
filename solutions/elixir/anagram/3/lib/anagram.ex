defmodule Anagram do
  @doc """
  Returns all candidates that are anagrams of, but not equal to, 'base'.
  """
  @spec match(String.t(), [String.t()]) :: [String.t()]
  def match(base, candidates) do
    downcased_base = String.downcase(base)
    sorted_base = sort(downcased_base)

    for candidate <- candidates,
        downcased_candidate = String.downcase(candidate),
        downcased_base != downcased_candidate,
        sorted_candidate = sort(candidate),
        sorted_base == sorted_candidate do
      candidate
    end
  end

  defp sort(string) do
    string
    |> String.downcase()
    |> String.graphemes()
    |> Enum.sort()
    |> Enum.join("")
  end
end
