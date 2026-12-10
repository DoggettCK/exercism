defmodule Username do
  @alphabet 'abcdefghijklmnopqrstuvwxyz_ßäöü' |> Enum.into(%{}, &{&1, true})

  def sanitize(username) do
    username
    |> Enum.filter(&Map.has_key?(@alphabet, &1))
    |> Enum.map(fn c ->
      case c do
        ?ä -> 'ae'
        ?ö -> 'oe'
        ?ü -> 'ue'
        ?ß -> 'ss'
        ^c -> c
      end
    end)
    |> List.flatten()
  end
end
