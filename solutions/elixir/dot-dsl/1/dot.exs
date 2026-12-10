defmodule Graph do
  defstruct attrs: [], nodes: [], edges: []

  def sorted(%Graph{} = g) do
    %Graph{ g |
      attrs: g.attrs |> Enum.sort,
      nodes: g.nodes |> Enum.sort,
      edges: g.edges |> Enum.sort,
    }
  end
end

defmodule Dot do
  defmacro graph(ast) do
    ast |> parse(%Graph{}) |> Graph.sorted |> Macro.escape
  end

  defp parse([do: nil], graph), do: graph
  defp parse([do: ast], graph), do: parse(ast, graph)

  defp parse({:__block__, _, []}, graph), do: graph
  defp parse({:__block__, _, [head | tail]}, graph), do: parse({:__block__, [], tail}, parse(head, graph))

  defp parse({:graph, _line, nil}, graph) do
    Map.update(graph, :attrs, [], &([] |> Enum.concat(&1)) )
  end

  defp parse({:graph, _line, [[]]}, graph) do
    Map.update(graph, :attrs, [], &([] |> Enum.concat(&1)) )
  end

  defp parse({:graph, _line, [[{k, v}]]}, graph) do
    Map.update(graph, :attrs, [{k, v}], &([{k, v}] |> Enum.concat(&1)) )
  end

  defp parse({var, _line, nil}, graph), do: add_node(graph, var, [])
  defp parse({var, _line, [[]]}, graph), do: add_node(graph, var, [])
  defp parse({var, _line, [[{k, v}]]}, graph), do: add_node(graph, var, [{k, v}])

  defp parse({:--, _line, [{a, _, _}, {b, _, nil}]}, graph) do
    Map.update(graph, :edges, [{a, b, []}], &([{a, b, []} | &1]))
  end

  defp parse({:--, _line, [{a, _, _}, {b, _, [[]]}]}, graph) do
    Map.update(graph, :edges, [{a, b, []}], &([{a, b, []} | &1]))
  end

  defp parse({:--, _line, [{a, _, _}, {b, _, [[{k, v}]]}]}, graph) do
    Map.update(graph, :edges, [{a, b, [{k, v}]}], &([{a, b, [{k, v}]} | &1]))
  end

  defp parse(_, _), do: raise ArgumentError

  defp add_node(graph, var, keywords) do
    Map.update(graph, :nodes, [{var, keywords}], &([{var, keywords} | &1]))
  end

end