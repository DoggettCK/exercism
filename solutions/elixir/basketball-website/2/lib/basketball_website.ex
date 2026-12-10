defmodule BasketballWebsite do
  def extract_from_path(data, path) do
    path
    |> String.split(".")
    |> do_extract(data, [])
  end

  defp do_extract([], _data, [head | _]), do: head

  defp do_extract([head | rest], data, stack) when is_map_key(data, head) do
    do_extract(rest, data[head], [data[head] | stack])
  end

  defp do_extract([_head | _rest], _data, _stack), do: nil

  def get_in_path(data, path) do
    path
    |> String.split(".")
    |> then(&get_in(data, &1))
  end
end
