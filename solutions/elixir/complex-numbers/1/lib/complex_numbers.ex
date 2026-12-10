defmodule ComplexNumbers do
  @typedoc """
  In this module, complex numbers are represented as a tuple-pair containing the real and
  imaginary parts.
  For example, the real number `1` is `{1, 0}`, the imaginary number `i` is `{0, 1}` and
  the complex number `4+3i` is `{4, 3}'.
  """
  @type complex :: {float, float}

  @doc """
  Return the real part of a complex number
  """
  @spec real(a :: complex) :: float
  def real({real, _}) do
    real
  end

  @doc """
  Return the imaginary part of a complex number
  """
  @spec imaginary(a :: complex) :: float
  def imaginary({_, imaginary}) do
    imaginary
  end

  @doc """
  Multiply two complex numbers, or a real and a complex number
  """
  @spec mul(a :: complex | float, b :: complex | float) :: complex
  def mul(a, {br, bi}) when is_number(a) do
    mul({a, 0}, {br, bi})
  end

  def mul({ar, ai}, b) when is_number(b) do
    {ar * b, ai * b}
  end

  def mul({ar, ai}, {br, bi}) do
    {ar * br - ai * bi, ai * br + ar * bi}
  end

  @doc """
  Add two complex numbers, or a real and a complex number
  """
  @spec add(a :: complex | float, b :: complex | float) :: complex
  def add(a, {br, bi}) when is_number(a) do
    add({a, 0}, {br, bi})
  end

  def add({ar, ai}, b) when is_number(b) do
    add({ar, ai}, {b, 0})
  end

  def add({ar, ai}, {br, bi}) do
    {ar + br, ai + bi}
  end

  @doc """
  Subtract two complex numbers, or a real and a complex number
  """
  @spec sub(a :: complex | float, b :: complex | float) :: complex
  def sub(a, {br, bi}) when is_number(a) do
    sub({a, 0}, {br, bi})
  end

  def sub({ar, ai}, b) when is_number(b) do
    sub({ar, ai}, {b, 0})
  end

  def sub({ar, ai}, {br, bi}) do
    {ar - br, ai - bi}
  end

  @doc """
  Divide two complex numbers, or a real and a complex number
  """
  @spec div(a :: complex | float, b :: complex | float) :: complex
  def div({ar, ai}, b) when is_number(b) do
    {ar / b, ai / b}
  end

  def div(a, {br, bi}) when is_number(a) do
    denominator = br ** 2 + bi ** 2

    reciprocal = {br / denominator, -bi / denominator}

    mul(a, reciprocal)
  end

  def div({ar, ai}, {br, bi}) do
    denominator = br ** 2 + bi ** 2

    {(ar * br + ai * bi) / denominator, (ai * br - ar * bi) / denominator}
  end

  @doc """
  Absolute value of a complex number
  """
  @spec abs(a :: complex) :: float
  def abs({ar, ai}) do
    :math.sqrt(ar ** 2 + ai ** 2)
  end

  @doc """
  Conjugate of a complex number
  """
  @spec conjugate(a :: complex) :: complex
  def conjugate({ar, ai}) do
    {ar, -ai}
  end

  @doc """
  Exponential of a complex number
  """
  @spec exp(a :: complex) :: complex
  def exp({ar, ai}) do
    e = :math.exp(1)

    mul(e ** ar, {:math.cos(ai), :math.sin(ai)})
  end
end
