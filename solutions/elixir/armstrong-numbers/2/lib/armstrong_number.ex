defmodule ArmstrongNumber do
  @moduledoc """
  Provides a way to validate whether or not a number is an Armstrong number
  """

  @spec valid?(integer) :: boolean
  def valid?(0), do: true

  def valid?(number) do
    length =
      number
      |> :math.log10()
      |> floor()
      |> Kernel.+(1)

    number
    |> Integer.digits()
    |> Enum.reduce(0, &(&1 ** length + &2))
    |> Kernel.==(number)
  end
end
