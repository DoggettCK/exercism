defmodule DNA do
  @codes %{
    ?\s => 0b0000,
    ?A => 0b0001,
    ?C => 0b0010,
    ?G => 0b0100,
    ?T => 0b1000
  }

  for {c, b} <- @codes do
    def encode_nucleotide(unquote(c)), do: unquote(b)
    def decode_nucleotide(unquote(b)), do: unquote(c)
  end

  def encode(dna) do
    do_encode(dna, "")
  end

  defp do_encode([], results), do: results

  defp do_encode([head | rest], results) do
    do_encode(rest, <<results::bitstring, encode_nucleotide(head)::4>>)
  end

  def decode(dna) do
    do_decode(dna, [])
  end

  defp do_decode("", results), do: results

  defp do_decode(<<x::4>>, results) do
    results ++ [decode_nucleotide(x)]
  end

  defp do_decode(<<x::4, rest::binary>>, results) do
    do_decode(rest, results ++ [decode_nucleotide(x)])
  end

  defp do_decode(<<x::4, y::4, rest::binary>>, results) do
    do_decode(rest, results ++ [decode_nucleotide(x), decode_nucleotide(y)])
  end
end
