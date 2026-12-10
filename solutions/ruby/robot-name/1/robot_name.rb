class Robot
		def initialize
				reset
		end

		def new_name
				('A'..'Z').to_a.shuffle.take(2).join + rand(1000).to_s.rjust(3, '0')
		end

		def name
				@name	
		end

		def reset
				@name = new_name
		end
end