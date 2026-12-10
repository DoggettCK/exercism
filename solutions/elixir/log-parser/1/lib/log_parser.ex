defmodule LogParser do
  def valid_line?(line) do
    Regex.match?(~r/^\[(DEBUG|INFO|WARNING|ERROR)\]/, line)
  end

  def split_line(line) do
    Regex.split(~r/<[=~*-]*>/, line)
  end

  def remove_artifacts(line) do
    Regex.replace(~r/end-of-line\d+/i, line, "")
  end

  def tag_with_user_name(line) do
    case Regex.scan(~r/User\s+([^\s]+)/, line, capture: :all_but_first) do
      [] ->
        line

      [[username]] ->
        "[USER] #{username} #{line}"
    end
  end
end
