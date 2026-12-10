class Phrase
  def initialize(phrase)
    @counts = Hash.new(0)

    phrase.split(/[^\w']/).reject{ |word| word.empty? }.each{ |word| @counts[word.downcase] += 1 }
  end

  def word_count
    @counts
  end
end