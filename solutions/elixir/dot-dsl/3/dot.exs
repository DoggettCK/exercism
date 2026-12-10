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
    ast
    |> parse(%Graph{})
    |> Graph.sorted
    |> Macro.escape
  end

  defp parse([do: nil], graph), do: graph
  defp parse([do: ast], graph), do: parse(ast, graph)

  defp parse({:__block__, _, []}, graph), do: graph
  defp parse({:__block__, _, [head | tail]}, graph), do: parse({:__block__, [], tail}, parse(head, graph))

  defp parse({:graph, _, nil}, graph), do: add_attr(graph, [])
  defp parse({:graph, _, [[]]}, graph), do: add_attr(graph, []) 
  defp parse({:graph, _, [[{k, v}]]}, graph), do: add_attr(graph, [{k, v}])

  defp parse({var, _, nil}, graph), do: add_node(graph, var, [])
  defp parse({var, _, [[]]}, graph), do: add_node(graph, var, [])
  defp parse({var, _, [[{k, v}]]}, graph), do: add_node(graph, var, [{k, v}])

  defp parse({:--, _, [{a, _, _}, {b, _, nil}]}, graph) do
    Map.update(graph, :edges, [{a, b, []}], &([{a, b, []} | &1]))
  end

  defp parse({:--, _, [{a, _, _}, {b, _, [[]]}]}, graph) do
    Map.update(graph, :edges, [{a, b, []}], &([{a, b, []} | &1]))
  end

  defp parse({:--, _, [{a, _, _}, {b, _, [[{k, v}]]}]}, graph) do
    Map.update(graph, :edges, [{a, b, [{k, v}]}], &([{a, b, [{k, v}]} | &1]))
  end

  defp parse(_, _), do: raise ArgumentError

  defp add_node(graph, var, kws) do
    Map.update(graph, :nodes, [{var, kws}], &[{var, kws} | &1])
  end

  defp add_attr(graph, kw_val) do
    Map.update(graph, :attrs, kw_val, &(kw_val ++ &1))
  end

  defp add_edge(graph, a, b, kw_val) do
    Map.update(graph, :edges, [{a, b, kw_val}], &[{a, b, kw_val} | &1])
  end

end