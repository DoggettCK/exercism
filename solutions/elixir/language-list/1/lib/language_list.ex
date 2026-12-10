defmodule LanguageList do
  def new(), do: []

  def add(list, language), do: [language | list]

  def remove([_ | list]), do: list

  def first([head | _]), do: head

  def count(list), do: do_count(list, 0)

  defp do_count([], count), do: count
  defp do_count([head | rest], count), do: do_count(rest, count + 1)

  def functional_list?([]), do: false
  def functional_list?(["Elixir" | list]), do: true
  def functional_list?([_ | list]), do: functional_list?(list)
end
