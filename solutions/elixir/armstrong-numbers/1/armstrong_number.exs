defmodule ArmstrongNumber do
  @moduledoc """
  Provides a way to validate whether or not a number is an Armstrong number
  """

  @spec is_valid?(integer) :: boolean
  def is_valid?(number) when is_integer(number) do
    digits = Integer.digits(number)

    is_armstrong?(number, digits, length(digits))
  end

  defp is_armstrong?(_number, _digits, 1), do: true

  defp is_armstrong?(number, digits, len) do
    digits
    |> Enum.map(fn digit ->
      digit
      |> :math.pow(len)
      |> round
    end)
    |> Enum.sum()
    |> Kernel.==(number)
  end
end
