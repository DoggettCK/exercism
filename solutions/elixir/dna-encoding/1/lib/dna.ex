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
    dna
    |> Enum.map(&encode_nucleotide/1)
    |> Enum.map(&<<&1::4>>)
    |> Enum.reduce("", &<<&2::bitstring, &1::bitstring>>)
  end

  def decode(dna) do
    do_decode(dna, [])
  end

  defp do_decode("", results), do: Enum.reverse(results)

  defp do_decode(<<x::4>>, results) do
    Enum.reverse([decode_nucleotide(x) | results])
  end

  defp do_decode(<<x::4, rest::binary>>, results) do
    do_decode(rest, [decode_nucleotide(x) | results])
  end

  defp do_decode(<<x::4, y::4, rest::binary>>, results) do
    do_decode(rest, [decode_nucleotide(y), decode_nucleotide(x) | results])
  end
end
