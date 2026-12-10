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

  def to_label(level, legacy?) do
    cond do
      level in Map.keys(@log_levels) ->
        cond do
          legacy? and level in @unknown_to_legacy ->
            :unknown

          true ->
            @log_levels[level]
        end

      true ->
        :unknown
    end
  end

  def alert_recipient(level, legacy?) do
    label = to_label(level, legacy?)

    cond do
      label == :error -> :ops
      label == :fatal -> :ops
      label == :unknown and legacy? -> :dev1
      label == :unknown and not legacy? -> :dev2
      true -> nil
    end
  end
end
