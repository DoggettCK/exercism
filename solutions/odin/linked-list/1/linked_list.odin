package linked_list

List :: struct {
	count: int,
	first: ^Node,
	last:  ^Node,
}

Node :: struct {
	prev: ^Node,
	next: ^Node,
	data: int,
}

Error :: enum {
	None,
	Empty_List,
}

// Create a new list containing 'elements'.
new_list :: proc(elements: ..int) -> List {
	list := List{}

	for e in elements {
		push(&list, e)
	}

	return list
}

// Deallocate the list
destroy_list :: proc(l: ^List) {
	for l.first != nil {
		head := l.first
		l.first = l.first.next
		free(head)
	}
}

// Insert a value at the head of the list.
unshift :: proc(l: ^List, value: int) {
	node := node_create(value)

	node.next = l.first

	if l.first != nil {
		l.first.prev = node
	} else {
		l.last = node
	}

	l.first = node
	l.count += 1
}

// Add a value to the tail of the list
push :: proc(l: ^List, value: int) {
	node := node_create(value)

	node.prev = l.last

	if l.last != nil {
		l.last.next = node
	} else {
		l.first = node
	}

	l.last = node
	l.count += 1
}

// Remove and return the value at the head of the list.
shift :: proc(l: ^List) -> (int, Error) {
	if l.first == nil {
		return 0, .Empty_List
	}

	return node_remove(l, l.first)
}

// Remove and return the value at the tail of the list.
pop :: proc(l: ^List) -> (int, Error) {
	if l.last == nil {
		return 0, .Empty_List
	}

	return node_remove(l, l.last)
}

// Reverse the elements in the list (in-place).
reverse :: proc(l: ^List) {
	for current := l.first; current != nil; current = current.prev {
		temp := current.next
		current.next = current.prev
		current.prev = temp
	}

	temp := l.first
	l.first = l.last
	l.last = temp
}

// Returns the number of elements in the list
count :: proc(l: List) -> int {
	return l.count
}

// Delete (only) the first element from the list with the given value.
// If the value is not in the list, do nothing.
delete :: proc(l: ^List, value: int) {
	for node := l.first; node != nil; node = node.next {
		if node.data == value {
			node_remove(l, node)
			return
		}
	}
}

@(private = "file")
node_create :: proc(data: int) -> ^Node {
	node := new(Node)

	node.data = data

	return node
}

@(private = "file")
node_remove :: proc(list: ^List, node: ^Node) -> (int, Error) {
	if node.prev != nil {
		node.prev.next = node.next
	} else {
		list.first = node.next
	}

	if node.next != nil {
		node.next.prev = node.prev
	} else {
		list.last = node.prev
	}

	data := node.data

	free(node)

	list.count -= 1

	return data, .None
}
