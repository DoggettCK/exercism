require 'set'

class Hamming
	def self.compute(source, dest)
		raise ArgumentError if source.length != dest.length

		source.chars.zip(dest.chars).inject(0) { |acc, x| acc + (Set.new(x).length - 1) }
	end
end