package bank_account

import "core:sync"

TransactionResult :: enum {
	Success,
	Account_Not_Open,
	Account_Already_Open,
	Invalid_Amount,
	Not_Enough_Balance,
}

Account :: struct {
	mutex:   sync.Mutex,
	opened:  bool,
	balance: u32,
}

open :: proc(self: ^Account) -> TransactionResult {
	sync.guard(&self.mutex)

	if self.opened {
		return .Account_Already_Open
	}

	self.balance = 0
	self.opened = true

	return .Success
}

close :: proc(self: ^Account) -> TransactionResult {
	sync.guard(&self.mutex)

	if !self.opened {
		return .Account_Not_Open
	}

	self.opened = false

	return .Success
}

read_balance :: proc(self: ^Account) -> (u32, TransactionResult) {
	sync.guard(&self.mutex)

	if !self.opened {
		return 0, .Account_Not_Open
	}

	return self.balance, .Success
}

deposit :: proc(self: ^Account, amount: u32) -> TransactionResult {
	if amount == 0 {
		return .Invalid_Amount
	}

	sync.guard(&self.mutex)

	if !self.opened {
		return .Account_Not_Open
	}

	self.balance += amount

	return .Success
}

withdraw :: proc(self: ^Account, amount: u32) -> TransactionResult {
	if amount == 0 {
		return .Invalid_Amount
	}

	sync.guard(&self.mutex)

	if !self.opened {
		return .Account_Not_Open
	}

	if amount > self.balance {
		return .Not_Enough_Balance
	}

	self.balance -= amount

	return .Success
}
