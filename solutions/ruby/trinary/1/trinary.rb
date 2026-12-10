# Trinary converter
class Trinary
  def initialize(trinary)
    @trinary = trinary
  end

  def to_decimal
    @trinary.chars.reverse.map.with_index { |c, i| c.to_i * 3**i }.inject :+
  end
end