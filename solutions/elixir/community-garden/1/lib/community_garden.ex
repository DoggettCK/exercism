# Use the Plot struct as it is provided
defmodule Plot do
  @enforce_keys [:plot_id, :registered_to]
  defstruct [:plot_id, :registered_to]
end

defmodule CommunityGarden do
  def start(opts \\ []) do
    Agent.start(fn -> %{registrations: %{}, last_id: 0} end, opts)
  end

  def list_registrations(pid) do
    Agent.get(pid, fn state ->
      state
      |> Map.get(:registrations)
      |> Map.values()
    end)
  end

  defp last_id(pid) do
    Agent.get(pid, fn state -> state[:last_id] end)
  end

  def register(pid, register_to) do
    next_id = last_id(pid) + 1
    plot = %Plot{plot_id: next_id, registered_to: register_to}

    Agent.update(pid, fn state ->
      %{state | registrations: Map.put(state.registrations, next_id, plot), last_id: next_id}
    end)

    plot
  end

  def release(pid, plot_id) do
    Agent.update(pid, fn state ->
      %{state | registrations: Map.delete(state.registrations, plot_id)}
    end)
  end

  def get_registration(pid, plot_id) do
    case Agent.get(pid, fn state -> Map.get(state.registrations, plot_id) end) do
      nil ->
        {:not_found, "plot is unregistered"}

      %Plot{} = plot ->
        plot
    end
  end
end
