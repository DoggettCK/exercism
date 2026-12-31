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
	if self.opened {
		return .Account_Already_Open
	}

	sync.mutex_lock(&self.mutex)
	defer sync.mutex_unlock(&self.mutex)

	self.balance = 0
	self.opened = true

	return .Success
}

close :: proc(self: ^Account) -> TransactionResult {
	if !self.opened {
		return .Account_Not_Open
	}

	sync.mutex_lock(&self.mutex)
	defer sync.mutex_unlock(&self.mutex)

	self.opened = false

	return .Success
}

read_balance :: proc(self: ^Account) -> (u32, TransactionResult) {
	if !self.opened {
		return 0, .Account_Not_Open
	}

	sync.mutex_lock(&self.mutex)
	defer sync.mutex_unlock(&self.mutex)

	return self.balance, .Success
}

deposit :: proc(self: ^Account, amount: u32) -> TransactionResult {
	if amount == 0 {
		return .Invalid_Amount
	}

	balance := read_balance(self) or_return

	sync.mutex_lock(&self.mutex)
	defer sync.mutex_unlock(&self.mutex)

	self.balance += amount

	return .Success
}

withdraw :: proc(self: ^Account, amount: u32) -> TransactionResult {
	if amount == 0 {
		return .Invalid_Amount
	}

	balance := read_balance(self) or_return

	if amount > balance {
		return .Not_Enough_Balance
	}

	sync.mutex_lock(&self.mutex)
	defer sync.mutex_unlock(&self.mutex)

	self.balance -= amount

	return .Success
}
