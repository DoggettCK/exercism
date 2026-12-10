defmodule TakeANumber do
  def start() do
    spawn(fn -> receiver(0) end)
  end

  defp receiver(state) do
    receive do
      {:report_state, sender_pid} ->
        send(sender_pid, state)
        receiver(state)

      {:take_a_number, sender_pid} ->
        send(sender_pid, state + 1)
        receiver(state + 1)

      :stop ->
        nil

      _ ->
        receiver(state)
    end
  end
end
