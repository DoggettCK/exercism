defmodule Lasagna do
  @expected_minutes_in_oven 40
  def expected_minutes_in_oven(), do: @expected_minutes_in_oven

  def remaining_minutes_in_oven(elapsed), do: expected_minutes_in_oven() - elapsed

  def preparation_time_in_minutes(layers), do: 2 * layers

  def total_time_in_minutes(layers, elapsed), do: elapsed + preparation_time_in_minutes(layers)

  def alarm(), do: "Ding!"
end
