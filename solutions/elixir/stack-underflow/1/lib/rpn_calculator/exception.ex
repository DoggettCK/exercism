defmodule RPNCalculator.Exception do
  defmodule DivisionByZeroError do
    defexception message: "division by zero occurred"
  end

  defmodule StackUnderflowError do
    @default_message "stack underflow occurred"

    defexception message: @default_message, context: nil

    @impl true
    def exception(context) do
      case context do
        [] ->
          %StackUnderflowError{}

        _ ->
          %StackUnderflowError{message: "#{@default_message}, context: #{context}"}
      end
    end
  end

  def divide([]), do: raise(StackUnderflowError.exception("when dividing"))
  def divide([0, _]), do: raise(DivisionByZeroError)
  def divide([a, b | _]), do: b / a
  def divide([_]), do: raise(StackUnderflowError.exception("when dividing"))
end
