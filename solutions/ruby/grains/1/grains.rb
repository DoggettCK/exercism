class Grains
  @@board = (0...64).map {|x| 2**x}
  @@total = @@board.reduce :+

  def self.square(n)
    @@board[n-1] 
  end

  def self.total
    @@total
  end
end