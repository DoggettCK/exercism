package change

import "core:slice"

Error :: enum {
	None,
	No_Solution_With_Given_Coins,
	Target_Cant_Be_Negative,
}

find_fewest_coins :: proc(coins: []int, target: int) -> (out: []int, err: Error) {
	if target < 0 {
		err = .Target_Cant_Be_Negative
		return
	}

	inf := target + 1

	dp := make([]int, inf)
	defer delete(dp)
	slice.fill(dp, inf)
	dp[0] = 0

	last := make([]int, inf)
	defer delete(last)

	for amount in 1 ..= target {
		for coin in coins {
			if coin > amount || dp[amount - coin] == inf {
				continue
			}

			coins_used := dp[amount - coin] + 1

			if coins_used >= dp[amount] {
				continue
			}

			dp[amount] = coins_used
			last[amount] = coin
		}
	}

	if dp[target] == inf {
		err = .No_Solution_With_Given_Coins
		return
	}

	result := make([dynamic]int, 0, dp[target])

	for remaining := target; remaining > 0; remaining -= last[remaining] {
		append(&result, last[remaining])
	}


	out = result[:]
	slice.sort(out)

	return
}
