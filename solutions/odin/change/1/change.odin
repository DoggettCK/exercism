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

	unreachable := target + 1

	dp := make([]int, unreachable)
	defer delete(dp)

	last := make([]int, unreachable)
	defer delete(last)

	slice.fill(dp, unreachable)
	dp[0] = 0

	for amount in 1 ..= target {
		for coin in coins {
			if coin > amount || dp[amount - coin] == unreachable {
				continue
			}

			if dp[amount - coin] + 1 >= dp[amount] {
				continue
			}

			dp[amount] = dp[amount - coin] + 1
			last[amount] = coin
		}
	}

	if dp[target] == unreachable {
		err = .No_Solution_With_Given_Coins
		return
	}

	result: [dynamic]int

	remaining := target

	for remaining > 0 {
		append(&result, last[remaining])
		remaining -= last[remaining]
	}

	out = result[:]
	slice.sort(out)
	err = .None

	return
}
