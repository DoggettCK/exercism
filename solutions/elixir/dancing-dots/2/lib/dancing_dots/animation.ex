defmodule DancingDots.Animation do
  @type dot :: DancingDots.Dot.t()
  @type opts :: keyword
  @type error :: any
  @type frame_number :: pos_integer

  @callback init(options :: opts) :: {:ok, opts} | {:error, error}
  @callback handle_frame(dot :: dot, frame_number :: frame_number, options :: opts) :: dot

  defmacro __using__(_opts) do
    quote do
      @behaviour DancingDots.Animation

      def init(options), do: {:ok, options}
      defoverridable init: 1
    end
  end
end

defmodule DancingDots.Flicker do
  use DancingDots.Animation
  alias DancingDots.Dot

  @impl DancingDots.Animation
  def handle_frame(%Dot{opacity: opacity} = dot, frame_number, _options)
      when rem(frame_number, 4) == 0 do
    %Dot{dot | opacity: opacity / 2}
  end

  @impl DancingDots.Animation
  def handle_frame(dot, _, _), do: dot
end

defmodule DancingDots.Zoom do
  use DancingDots.Animation
  alias DancingDots.Dot

  @impl DancingDots.Animation
  def init(opts) do
    velocity = Keyword.get(opts, :velocity)

    if is_number(velocity) do
      {:ok, opts}
    else
      {:error,
       "The :velocity option is required, and its value must be a number. Got: #{inspect(velocity)}"}
    end
  end

  @impl DancingDots.Animation
  def handle_frame(%Dot{radius: radius} = dot, frame_number, options) do
    velocity = Keyword.get(options, :velocity)

    %Dot{dot | radius: radius + (frame_number - 1) * velocity}
  end
end
