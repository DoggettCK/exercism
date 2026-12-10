defmodule SecretHandshake do
  import Bitwise

  @doc """
  Determine the actions of a secret handshake based on the binary
  representation of the given `code`.

  If the following bits are set, include the corresponding action in your list
  of commands, in order from lowest to highest.

  1 = wink
  10 = double blink
  100 = close your eyes
  1000 = jump

  10000 = Reverse the order of the operations in the secret handshake
  """
  @spec commands(code :: integer) :: list(String.t())
  def commands(code) do
    [
      "wink",
      "double blink",
      "close your eyes",
      "jump"
    ]
    |> Enum.with_index(fn e, i ->
      {e, 1 <<< i, code}
    end)
    |> Enum.reduce([], &maybe_add_step/2)
    |> maybe_reverse(code)
  end

  defp flag_set?(flags, flag_to_check) do
    flag_to_check == (flags &&& flag_to_check)
  end

  defp maybe_add_step({step, flag, input}, acc) do
    if flag_set?(input, flag) do
      [step | acc]
    else
      acc
    end
  end

  defp maybe_reverse(steps, input) do
    # This looks backwards, but since we're prepending to the list with `|` for
    # speed, it's already reversed, so we need to flip the logic.
    if flag_set?(input, 0b10000) do
      steps
    else
      Enum.reverse(steps)
    end
  end
end
