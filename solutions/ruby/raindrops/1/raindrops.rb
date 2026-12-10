require 'prime'

class Raindrops
	WORDS = {
		3 => "Pling",
		5 => "Plang",
		7 => "Plong"
	}

	def self.convert(n)
		# use built-in function to get list of lists containing 
		# [[prime_factor, num_occurrences], [prime_factor, num_occurrences], ...]
		# then convert it to a Hash
		factors = Hash[Prime.prime_division(n)]
			
		# Select only the key/value pairs that occur in the list of factors we're looking for.
		# Rails has Hash#slice, which is effectively what I'm doing here.
		common_factors = WORDS.select { |key, _|
			factors.include? key
		}

		# If common_factors is now empty, it's not divisible by 3, 5, or 7, so just return n
		# Otherwise, we now have a hash containing only the values that are both
		# factors of n and in the WORDS hash, so we can just join the values
		common_factors.empty? ? n.to_s : common_factors.values().join
	end
end