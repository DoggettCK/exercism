defmodule Rules do
  def eat_ghost?(true, true), do: true
  def eat_ghost?(_power_pellet_active, _touching_ghost), do: false

  def score?(touching_power_pellet, touching_dot), do: touching_power_pellet or touching_dot

  def lose?(power_pellet_active, true), do: not power_pellet_active
  def lose?(_power_pellet_active, _touching_ghost), do: false

  def win?(true, true, _touching_ghost), do: true
  def win?(true, _power_pellet_active, false), do: true
  def win?(_has_eaten_all_dots, _power_pellet_active, _touching_ghost), do: false
end
