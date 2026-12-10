defmodule BirdCount do
  def today([]), do: nil
  def today([head | _]), do: head

  def increment_day_count([]), do: [1]
  def increment_day_count([head | rest]), do: [head + 1 | rest]

  def has_day_without_birds?([]), do: false
  def has_day_without_birds?([0 | _rest]), do: true
  def has_day_without_birds?([_ | rest]), do: has_day_without_birds?(rest)

  def total(list, count \\ 0)
  def total([], count), do: count
  def total([head | rest], count), do: total(rest, head + count)

  def busy_days(list, count \\ 0)
  def busy_days([], count), do: count
  def busy_days([head | rest], count) when head >= 5, do: busy_days(rest, count + 1)
  def busy_days([_ | rest], count), do: busy_days(rest, count)
end
