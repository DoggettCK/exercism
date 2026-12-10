defmodule Username do
  @alphabet 'abcdefghijklmnopqrstuvwxyz_ßäöü'

  def sanitize(username) do
    username
    |> Enum.map(fn c ->
      cond do
        c == ?ä -> 'ae'
        c == ?ö -> 'oe'
        c == ?ü -> 'ue'
        c == ?ß -> 'ss'
        c in @alphabet -> c
        true -> []
      end
    end)
    |> List.flatten()
  end
end
