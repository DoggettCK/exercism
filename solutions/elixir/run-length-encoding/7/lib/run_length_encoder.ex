defmodule RunLengthEncoder do
  @doc """
  Generates a string where consecutive elements are represented as a data value and count.
  "AABBBCCCC" => "2A3B4C"
  For this example, assume all input are strings, that are all uppercase letters.
  It should also be able to reconstruct the data into its original form.
  "2A3B4C" => "AABBBCCCC"
  """
  @spec encode(String.t()) :: String.t()
  def encode(string) do
    string
    |> String.graphemes()
    |> Enum.chunk_by(& &1)
    |> Enum.reduce("", fn
      [single], acc ->
        acc <> single

      [c | _] = l, acc ->
        acc <> "#{length(l)}" <> c
    end)
  end

  @spec decode(String.t()) :: String.t()
  def decode(""), do: ""

  def decode(string) do
    case Integer.parse(string) do
      {count, <<char::binary-size(1), rest::binary>>} ->
        String.duplicate(char, count) <> decode(rest)

      :error ->
        <<char::binary-size(1), rest::binary>> = string
        char <> decode(rest)
    end
  end
end
