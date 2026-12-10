defmodule DNA do
  def encode_nucleotide(?\s), do: 0b0000
  def encode_nucleotide(?A), do: 0b0001
  def encode_nucleotide(?C), do: 0b0010
  def encode_nucleotide(?G), do: 0b0100
  def encode_nucleotide(?T), do: 0b1000

  def decode_nucleotide(0b0000), do: ?\s
  def decode_nucleotide(0b0001), do: ?A
  def decode_nucleotide(0b0010), do: ?C
  def decode_nucleotide(0b0100), do: ?G
  def decode_nucleotide(0b1000), do: ?T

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
