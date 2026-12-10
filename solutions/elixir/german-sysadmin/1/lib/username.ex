defmodule Username do
  @alphabet 'abcdefghijklmnopqrstuvwxyz_ßäöü' |> Enum.into(%{}, &{&1, true})

  def sanitize(username) do
    username
    |> Enum.filter(&Map.has_key?(@alphabet, &1))
    |> to_string()
    |> String.replace("ä", "ae")
    |> String.replace("ö", "oe")
    |> String.replace("ü", "ue")
    |> String.replace("ß", "ss")
    |> to_charlist()
  end
end
