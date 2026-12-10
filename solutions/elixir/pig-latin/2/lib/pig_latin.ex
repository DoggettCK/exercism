defmodule PigLatin do
  @doc """
  Given a `phrase`, translate it a word at a time to Pig Latin.
  """
  @spec translate(phrase :: String.t()) :: String.t()
  def translate(phrase) do
    phrase
    |> String.split(" ")
    |> Enum.map_join(" ", &to_pig_latin/1)
  end

  @ay "ay"
  @consonant_pairs ["ch", "sch", "qu", "squ", "thr", "th", "rh"]
  @vowel_pairs ["xr", "yt"]
  @consonants "bcdfghjklmnpqrstvwxyz" |> String.graphemes()
  @vowels "aeiou" |> String.graphemes()

  for sound <- @consonant_pairs do
    defp to_pig_latin(unquote(sound) <> rest), do: pig_latinize_consonants(unquote(sound), rest)
  end

  for sound <- @vowel_pairs do
    defp to_pig_latin(unquote(sound) <> rest), do: pig_latinize_vowels(unquote(sound), rest)
  end

  for sound <- @consonants do
    defp to_pig_latin(unquote(sound) <> rest), do: pig_latinize_consonants(unquote(sound), rest)
  end

  for sound <- @vowels do
    defp to_pig_latin(unquote(sound) <> rest), do: pig_latinize_vowels(unquote(sound), rest)
  end

  defp pig_latinize_consonants(sound, suffix), do: suffix <> sound <> @ay
  defp pig_latinize_vowels(sound, suffix), do: sound <> suffix <> @ay
end
