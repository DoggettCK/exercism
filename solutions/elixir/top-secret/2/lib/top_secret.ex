defmodule TopSecret do
  def to_ast(string) do
    Code.string_to_quoted!(string)
  end

  def decode_secret_message_part({op, _, args} = ast, acc) when op in ~w(def defp)a do
    {ast, [get_code_from_function_name(args) | acc]}
  end

  def decode_secret_message_part(ast, acc), do: {ast, acc}

  defp get_code_from_function_name(args) do
    case args do
      [{:when, _, when_args} | _] ->
        get_code_from_function_name(when_args)

      [{_func_name, _, nil} | _] ->
        ""

      [{func_name, _, func_args} | _] when is_list(args) ->
        func_name
        |> to_string()
        |> String.slice(0, length(func_args))
    end
  end

  def decode_secret_message(string) do
    string
    |> to_ast()
    |> Macro.prewalk([], &decode_secret_message_part/2)
    |> Kernel.elem(1)
    |> Enum.reverse()
    |> Enum.join()
  end
end
