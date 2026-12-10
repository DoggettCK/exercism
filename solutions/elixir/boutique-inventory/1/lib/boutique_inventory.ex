defmodule BoutiqueInventory do
  def sort_by_price(inventory) do
    Enum.sort_by(inventory, & &1.price)
  end

  def with_missing_price(inventory) do
    Enum.filter(inventory, &is_nil(&1.price))
  end

  def update_names(inventory, old_word, new_word) do
    Enum.map(inventory, &%{&1 | name: String.replace(&1.name, old_word, new_word)})
  end

  def increase_quantity(item, count) do
    %{
      item
      | quantity_by_size:
          item.quantity_by_size
          |> Enum.map(fn {k, v} -> {k, v + count} end)
          |> Enum.into(%{})
    }
  end

  def total_quantity(item) do
    item
    |> get_in([:quantity_by_size])
    |> Map.values()
    |> Enum.sum()
  end
end
