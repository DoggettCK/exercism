defmodule LogLevel do
  @log_levels %{
    0 => :trace,
    1 => :debug,
    2 => :info,
    3 => :warning,
    4 => :error,
    5 => :fatal
  }

  @unknown_to_legacy [0, 5]

  for {level_int, level_atom} <- @log_levels do
    def to_label(unquote(level_int), false), do: unquote(level_atom)

    if level_int in @unknown_to_legacy do
      def to_label(unquote(level_int), _), do: :unknown
    else
      def to_label(unquote(level_int), _), do: unquote(level_atom)
    end
  end

  def to_label(_, _legacy), do: :unknown

  def alert_recipient(level, legacy?) do
    # Please implement the alert_recipient/2 function
    level
    |> to_label(legacy?)
    |> do_alert_recipient(legacy?)
  end

  defp do_alert_recipient(:error, _legacy?), do: :ops
  defp do_alert_recipient(:fatal, _legacy?), do: :ops
  defp do_alert_recipient(:unknown, true), do: :dev1
  defp do_alert_recipient(:unknown, false), do: :dev2
  defp do_alert_recipient(_level, _legacy?), do: nil
end
