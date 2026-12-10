defmodule Prime do
  @doc """
  Generates the nth prime.
  """
  @spec nth(non_neg_integer) :: non_neg_integer
  def nth(count) do
    2
    |> Stream.iterate(&(&1 + 1))
    |> Enum.reduce_while(%{}, fn i, primes ->
      if map_size(primes) == count do
        {:halt, primes |> Enum.max_by(fn {k, _} -> k end) |> elem(0)}
      else
        {:cont, maybe_insert_prime(i, primes)}
      end
    end)
  end

  defp maybe_insert_prime(n, primes) do
    limit = trunc(:math.sqrt(n)) + 1

    if primes
       |> Map.filter(fn {k, _} -> k <= limit end)
       |> Enum.find(fn {k, _} -> rem(n, k) == 0 end) do
      primes
    else
      Map.put(primes, n, n)
    end
  end
end
